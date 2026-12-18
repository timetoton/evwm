# evwm

evwm is a small X11 window manager written in C. It is an early-stage project that currently provides only the basic Xlib setup.

## Current state

- Opens a connection to the X server and reports an error if the display cannot be opened.
- Resolves the default root window and registers an X error handler that prints error messages to stderr.
- Substructs the root window to receive `SubstructureRedirectMask` and `SubstructureNotifyMask` events.
- Does not yet process events, manage windows, or provide key bindings.

Note: the current code assigns the opened `Display` pointer to a local parameter and exits before starting the event loop, so `main` returns immediately.

## Requirements

- X11 development headers and libraries
- A C compiler and `make`

On Debian-based systems, install the X11 headers with:

```sh
sudo apt install build-essential libx11-dev
```

## Building

```sh
make
```

This produces the `evwm` binary in the project root.

## Running

Start evwm from a terminal or an X session startup script:

```sh
./evwm
```

## Installing

```sh
sudo make install
```

The default installation prefix is `/usr/local`. Override it with `PREFIX`, for example:

```sh
make install PREFIX="$HOME/.local"
```

To remove the installed binary:

```sh
sudo make uninstall
```

To remove build artifacts:

```sh
make clean
```

## Project layout

- `src/main/main.c` - entry point, display initialization, root window setup, and X error handler.
- `include/` - header directory (currently empty).
- `Makefile` - build, clean, install, and uninstall targets.
