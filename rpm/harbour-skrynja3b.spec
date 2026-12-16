%define name harbour-skrynja3b
%define version 1.0.0
%define release 1

Name: %{name}
Summary: Skrynja 3B - ACP-klient til Vibe Code
Version: %{version}
Release: %{release}
License: MIT
Source0: %{name}-%{version}.tar.gz
Requires: sailfishsilica-qt5
BuildRequires: pkgconfig(sailfishapp-qt5)
BuildRequires: pkgconfig(Qt5Core)
BuildRequires: pkgconfig(Qt5Gui)
BuildRequires: pkgconfig(Qt5Qml)
BuildRequires: pkgconfig(Qt5Quick)

%description
Skrynja 3B er en Sailfish OS-applikation der forbinder til Mistral AI's
kodningsagent Vibe Code gennem Agent Client Protocol (ACP).
Appen giver en chat-brugerflade på Jolla Phone til at sende impulser
og modtage svar fra agenten.

%prep
%setup -q -n %{name}-%{version}

%build
qmake harbour-skrynja3b.pro
make %{?_smp_mflags}

%install
rm -rf %{buildroot}
%make_install INSTALL_ROOT=%{buildroot}

%files
%defattr(-,root,root,-)
/usr/bin/%{name}
/usr/share/%{name}/qml/*
/usr/share/applications/%{name}.desktop
/usr/share/icons/hicolor/86x86/apps/%{name}.png
