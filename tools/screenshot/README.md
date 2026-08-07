# Screenshot harness

README screenshots are rendered by the real `luna-view.c`; the application source is included unchanged by `screenshot_main.c`. The only replacement is a small GLFW-compatible layer used for capture environments where the GLFW development package is unavailable.

The compatibility layer creates the OpenGL context through the SDL2 runtime and captures the application framebuffer to PPM. It is intentionally limited to the GLFW surface used by Luna View and is not a general GLFW replacement.

Example build from the repository root:

```sh
cc -O2 -std=c11 -Wall -Wextra \
  -D_POSIX_C_SOURCE=200809L -D_XOPEN_SOURCE=700 \
  -Iluna-ui -Itools/screenshot \
  -o luna-view-shot \
  tools/screenshot/screenshot_main.c tools/screenshot/glfw_compat.c \
  -ldl -lm -lpthread
```

Headless capture with Xvfb/Mesa:

```sh
xvfb-run -a -s '-screen 0 1400x900x24 +extension GLX +render -noreset' \
  env LIBGL_ALWAYS_SOFTWARE=1 \
      GLFW_CAPTURE_PATH=shot.ppm GLFW_CAPTURE_FRAMES=3 \
      ./luna-view-shot photo.png
```

Optional capture-only skins are selected with `LUNA_VIEW_SCREENSHOT_SKIN=light` or `warm`. They only affect the screenshot harness; the application itself is not modified.
