{
  lib,
  stdenv,
  cmake,
  makeBinaryWrapper,
  pkg-config,
  cairo,
  gtest,
  hyprtoolkit,
  hyprutils,
  libdrm,
  libnotify,
  libpng,
  libxkbcommon,
  pixman,
  wl-clipboard,
  version ? "git",
}:
stdenv.mkDerivation {
  pname = "hyprscreenshot";
  inherit version;

  src = ../.;

  nativeBuildInputs = [
    cmake
    makeBinaryWrapper
    pkg-config
  ];

  buildInputs = [
    cairo
    gtest
    hyprtoolkit
    hyprutils
    libdrm
    libpng
    libxkbcommon
    pixman
  ];

  strictDeps = true;

  postInstall = ''
    wrapProgram $out/bin/hyprscreenshot \
      --suffix PATH : ${
        lib.makeBinPath [
          libnotify
          wl-clipboard
        ]
      }
  '';

  meta = {
    homepage = "https://github.com/hyprwm/hyprscreenshot";
    description = "A screenshot utility for Wayland compositors";
    license = lib.licenses.bsd3;
    platforms = lib.platforms.linux;
    mainProgram = "hyprscreenshot";
  };
}
