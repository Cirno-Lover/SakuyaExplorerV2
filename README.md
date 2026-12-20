# SakuyaExplorer

## Overview

SakuyaExplorer is a Touhou-inspired Linux file manager. It is designed to be generally lightweight, and is coded using Qt6. It started as a simple personal
project to learn programming, but has become a fully functional application. It has only been tested under Wayland.

![SakuyaExplorer showing bookmarks, the filesystem, and Sakuya Izayoi](docs/screenshot.png)

## Installation

Build requirements: a C++20 compiler, CMake 4.3 or newer, Ninja, pkg-config, Qt 6.7 or newer (Widgets, Multimedia, and Multimedia Widgets), and GLib 2.0 development files (GIO).

### To install on Fedora 44 or newer:

Install dependencies:

```bash
sudo dnf install gcc-c++ cmake ninja-build qt6-qtbase-devel qt6-qtmultimedia-devel glib2-devel pkgconf-pkg-config
```

Run from the project directory:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr/local
cmake --build build
sudo cmake --install build
```

Run:

```bash
SakuyaExplorerV2
```

## Features

SakuyaExplorer currently features file navigation, copying, cutting, pasting, trashing, and deleting files, with both context menus and keyboard shortcuts,
arrow key navigation, bookmarks, tabs, multi-threaded processing, mounted drive navigation, recursive file operations, recursive file searches,
and Sakuya Izayoi.

## Notice

Sakuya Izayoi and Touhou Project belong to ZUN and Team Shanghai Alice.

SakuyaExplorer is an independent fan project and is not officially affiliated with Touhou Project.

## Development Status

SakuyaExplorer is considered under active development, but is not currently my main focus, so updates to the project may be slow.
