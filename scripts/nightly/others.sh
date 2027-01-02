#!/bin/bash
# Made by Claude Opus 5.6
# Build packages from specs and PKGBUILDs (must be run as root in a container)
# docker run --rm -e DATE=20270102 -v "$PWD":/awf fedora:latest bash /awf/scripts/nightly/others.sh

cd "$(dirname "$0")" || exit 1
source /etc/os-release
version=$(sed -n 's/^AC_INIT(.*\[\([0-9.]*\)\], \[http.*/\1/p' ../../configure.ac)
temp=awf-extended-$version
builder=$PWD/builder
result=0

mkdir -p builder
rm -rf builder/*

# install tools
case $ID in
	arch)
		pacman -Syu --noconfirm || exit 1
		useradd -m builder
		echo "builder ALL=(ALL) NOPASSWD: ALL" > /etc/sudoers.d/builder
		;;
	opensuse*)
		install="zypper -n install"
		$install rpm-build make gettext-tools
		;;
	*)
		install="dnf -y install"
		$install rpm-build make || exit 1
		;;
esac

# copy to a tmp directory
mkdir /tmp/$temp || exit 1
cp -r ../../* /tmp/$temp/
rm -rf /tmp/$temp/scripts/*/builder/
cd /tmp
tar czf $temp.tar.gz $temp

build_arch() {
	cp ../$temp.tar.gz .
	cp ../$temp/scripts/archlinux/PKGBUILD.$engine PKGBUILD
	sed -i "s/^pkgrel=.*/pkgrel=0.$DATE/" PKGBUILD
	chown -R builder .
	su builder -c "makepkg -s --noconfirm"
}

build_rpm() {
	mkdir SOURCES
	cp ../$temp.tar.gz SOURCES/awf-$engine-$version.tar.gz
	cp ../$temp/scripts/${ID%%-*}/awf-$engine.spec .
	sed -i "s/%mkrel 1/%{mkrel 1}/; /^Release:/s/$/~nightly$DATE/" awf-$engine.spec
	$install $(rpmspec -q --buildrequires awf-$engine.spec | sed 's/ .*//')
	rpmbuild -D "_topdir $PWD" -bb awf-$engine.spec
}

for engine in gtk2 gtk3 gtk4 hdy adw qt5 qt6; do

	printf "\n\n################################################################### $ID ## awf-$engine\n\n"
	mkdir /tmp/awf-$engine
	cd /tmp/awf-$engine
	if [ $ID = "arch" ]; then build_arch; else build_rpm; fi

	# missing build dependencies: 8=makepkg 11=rpmbuild
	case $? in
		0) find . -regex ".*/awf-$engine-[0-9].*\.\(rpm\|zst\)" -exec cp {} $builder/ \; ;;
		8|11) echo "::warning::$PRETTY_NAME: awf-$engine skipped (missing build dependencies)" ;;
		*) echo "::error::$PRETTY_NAME: awf-$engine failed"; result=1 ;;
	esac
done

# add the distribution in the file name when missing
for file in $builder/*; do
	case $ID in
		arch)      mv $file ${file/-x86_64/-arch-x86_64} ;;
		opensuse*) mv $file ${file/.x86_64/.tumbleweed.x86_64} ;;
	esac
done

printf "\n\n"
ls -lh $builder/* || exit 1
exit $result
