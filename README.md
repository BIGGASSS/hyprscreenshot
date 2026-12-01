## hyprscreenshot

A simple screenshot utility for Wayland compositors written in hyprtoolkit

![](./assets/preview.png)

## Features

- Annotation on the screenshot
- Copy / Save / Copy + Save
- Decorating the result (shadow / rounding)
- Notifying of the result
- Capturing a region, a monitor or everything without interaction
- Writing the image to stdout

See `--help` for more, or the wiki.

## Build

```sh
cmake -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE:STRING=Release -S . -B build
cmake --build build -j$(nproc)
```

Dependencies:
- hyprtoolkit
- hyprutils
- cairo
- libpng
