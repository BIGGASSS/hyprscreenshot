{
  lib,
  stdenv,
  cmake,
  pkg-config,
  gtest,
  hyprtoolkit,
  hyprutils,
  libdrm,
  libpng,
  libxkbcommon,
  pixman,
  version ? "git",
}:
stdenv.mkDerivation {
  pname = "hyprscreenshot";
  inherit version;

  src = ../.;

  nativeBuildInputs = [
    cmake
    pkg-config
  ];

  buildInputs = [
    gtest
    hyprtoolkit
    hyprutils
    libdrm
    libpng
    libxkbcommon
    pixman
  ];

  strictDeps = true;

  meta = {
    homepage = "https://github.com/hyprwm/hyprscreenshot";
    description = "A screenshot utility for Wayland compositors";
    license = lib.licenses.bsd3;
    platforms = lib.platforms.linux;
    mainProgram = "hyprscreenshot";
  };
}
