Name:          awf-adw
Version:       4.4.0
Release:       %mkrel 1
Summary:       Theme preview application for Adwaita
Summary(fr):   Application d'aperçu de thème pour Adwaita
License:       GPLv3+ and MIT
Group:         Development/Basic
URL:           https://github.com/luigifab/awf-extended
Source0:       %{url}/archive/v%{version}/%{name}-%{version}.tar.gz

BuildRequires: aspell-fr
BuildRequires: autoconf
BuildRequires: automake
BuildRequires: desktop-file-utils
BuildRequires: fonts-ttf-dejavu
BuildRequires: libnotify-devel >= 0.7.0
BuildRequires: librsvg
BuildRequires: gcc
BuildRequires: gettext
BuildRequires: gtk4-devel >= 4.14.0
BuildRequires: libadwaita-devel >= 1.5.0
Requires:      gtk4 >= 4.14.0
Requires:      libadwaita >= 1.5.0
Requires:      hicolor-icon-theme
Requires:      libnotify >= 0.7.0

%description %{expand:
A widget factory is a theme preview application for GTK and Qt. It
displays the various widget types in a single window allowing to see
the visual effect of the applied theme.

This package provides the program for Adwaita.}

%description -l fr %{expand:
La fabrique à widgets est une application d'aperçu de thème pour GTK
et Qt. Elle affiche les différents types de widgets dans une seule
fenêtre permettant de voir l'effet visuel du thème appliqué.

Ce paquet fournit le programme pour Adwaita.}


%prep
%setup -q -n awf-extended-%{version}

%build
autoreconf -fi
%configure --enable-only-adw
%make_build

%install
%make_install
%find_lang %{name} --with-man

%files -f %{name}.lang
%license LICENSE
%doc README.md
%{_bindir}/%{name}
%{_datadir}/applications/%{name}.desktop
%{_datadir}/metainfo/fr.luigifab.awfadw.metainfo.xml
%{_datadir}/icons/hicolor/*/apps/%{name}.png
%{_datadir}/icons/hicolor/scalable/apps/%{name}.svg
%{_datadir}/bash-completion/completions/%{name}
%{_mandir}/man1/%{name}.1*


%changelog
* Wed Mar 03 2027 Fabrice Creuzot <code@luigifab.fr> - 4.4.0-1.mga
- New upstream release

* Fri Jan 01 2027 Fabrice Creuzot <code@luigifab.fr> - 4.3.0-1.mga
- Initial Mageia package release (Closes: mbz#32827)




















































