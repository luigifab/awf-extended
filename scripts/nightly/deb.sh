#!/bin/bash
# Made by Claude Opus 5.6
# Compile source packages prepared by scripts/debian*/deb.sh (must be run as root in a container)
# docker run --rm -e DATE=20270102 -v "$PWD":/awf ubuntu:noble bash /awf/scripts/nightly/deb.sh noble

cd "$(dirname "$0")" || exit 1
export DEBIAN_FRONTEND=noninteractive DEB_BUILD_OPTIONS=noautodbgsym
scripts=$(dirname "$PWD")
serie=$1
result=0

mkdir -p builder
rm -rf builder/*
apt-get update && apt-get install -y build-essential || exit 1

case $serie in
	testing)  files="$scripts/debian-*/builder/*-[0-9].dsc" ;;
	unstable) files="$scripts/debian/builder/*-[0-9].dsc" ;;
	mx*)      files="$scripts/debian/builder/*~$serie+1.dsc" ;;
	*)        files="$scripts/debian-*/builder/*+$serie.dsc" ;;
esac

for file in $files; do

	name=$(basename $file .dsc)
	printf "\n\n################################################################### $serie ## $name\n\n"
	mkdir /tmp/$name
	dpkg-source -x $file /tmp/$name/src || exit 1
	cd /tmp/$name/src

	sed -i "1s/)/~nightly$DATE)/" debian/changelog

	# no apt-get build-dep with trusty
	apt-get install -y $(sed -n 's/^Build-Depends: //p' debian/control | sed 's/([^)]*)//g; s/,//g; s/-compat//')
	if ! dpkg-checkbuilddeps; then
		echo "::warning::$serie: $name skipped (missing build dependencies)"
	elif ! dpkg-buildpackage -us -uc -b; then
		echo "::error::$serie: $name failed"
		result=1
	fi
done

# add the serie in the file name when missing (same names for testing and unstable)
for file in /tmp/awf-*/*.deb; do
	cp $file $scripts/nightly/builder/$(basename $file | sed "s/-\([0-9]*\)~nightly/-\1+$serie~nightly/")
done

printf "\n\n"
ls -lh $scripts/nightly/builder/*.deb || exit 1
exit $result
