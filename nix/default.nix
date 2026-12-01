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
  tesseract5,
  wl-clipboard,
  # for OCR, e.g. [ "jpn" ]. There is always english
  ocrLanguages ? [ ],
  version ? "git",
}:
let
  tesseract = tesseract5.override { enableLanguages = lib.unique ([ "eng" ] ++ ocrLanguages); };
in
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

  # it's loaded while running, so the fixup would remove it
  postFixup = ''
    patchelf --add-rpath ${lib.makeLibraryPath [ tesseract ]} $out/bin/.hyprscreenshot-wrapped
  '';

  passthru = { inherit tesseract; };

  meta = {
    homepage = "https://github.com/hyprwm/hyprscreenshot";
    description = "A screenshot utility for Wayland compositors";
    license = lib.licenses.bsd3;
    platforms = lib.platforms.linux;
    mainProgram = "hyprscreenshot";
  };
}
