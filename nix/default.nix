{
  lib,
  stdenv,
  cmake,
  pkg-config,
  hyprtoolkit,
  hyprutils,
  libdrm,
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
    hyprtoolkit
    hyprutils
    libdrm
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
