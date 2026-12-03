Name: inkglass
Version: 0.1.2
Release: 1%{?dist}
Summary: Lightweight desktop annotation overlay for KDE Wayland
License: MIT
URL: https://github.com/barath-207/InkGlass
Source0: %{name}-%{version}.tar.gz
BuildRequires: cmake
BuildRequires: ninja-build
BuildRequires: gcc-c++
BuildRequires: qt6-qtbase-devel
Requires: qt6-qtbase
BuildArch: x86_64
%description
A temporary transparent drawing overlay with four pen colours and a floating toolbar with click-through screen interaction mode.
%prep
%autosetup -n %{name}-%{version}
%build
%cmake -G Ninja -DCMAKE_BUILD_TYPE=Release
%cmake_build
%install
%cmake_install
%files
%{_bindir}/inkglass
%{_datadir}/applications/inkglass.desktop
%{_datadir}/icons/hicolor/scalable/apps/inkglass.svg
%changelog
* Thu Dec 03 2026 InkGlass contributors - 0.1.2-1
- Add screen interaction mode with click-through overlay input
- Keep floating toolbar accessible while interacting with underlying apps
- Preserve annotations while switching between drawing and interaction modes
- Improve performance and pressure-sensitive stroke rendering