# OpenRGB Pixel Screen Plugin
![Github All Releases](https://img.shields.io/github/downloads/qiangqiang101/OpenRGBPixelScreenPlugin/total.svg)
![GitHub release (latest by date)](https://img.shields.io/github/v/release/qiangqiang101/OpenRGBPixelScreenPlugin)
![GitHub](https://img.shields.io/github/license/qiangqiang101/OpenRGBPixelScreenPlugin)
![GitHub branch checks state](https://img.shields.io/github/checks-status/qiangqiang101/OpenRGBPixelScreenPlugin/master)
![GitHub issues](https://img.shields.io/github/issues/qiangqiang101/OpenRGBPixelScreenPlugin)
![GitHub forks](https://img.shields.io/github/forks/qiangqiang101/OpenRGBPixelScreenPlugin?style=social)
![GitHub Repo stars](https://img.shields.io/github/stars/qiangqiang101/OpenRGBPixelScreenPlugin?style=social)
![YouTube Channel Subscribers](https://img.shields.io/youtube/channel/subscribers/UCAZlasvEy1euunP1M7nwj5Q?style=social)
[![Donate via PayPal](https://img.shields.io/badge/Donate-Paypal-brightgreen)](https://paypal.me/imnotmental)
[![Follow on Patreon](https://img.shields.io/badge/Donate-Patreon-orange)](https://www.patreon.com/imnotmental)

[中文 README](README.CN.md)

![Device](pic/device.jpg)
![Plugin](pic/plugin.jpg)

Render custom scrolling text, clock, hardware sensors, pixel art and Spotify lyrics on OpenRGB matrices.

# 🛠️ Download
## OpenRGB 1.0 or newer (Plugin API Version 5)
### Gitlab
- [Windows 64](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API5%20Windows%20x64)
- [Linux amd64](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API5%20Linux%20amd64)
- [Linux arm64](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API5%20Linux%20arm64)
- [Linux armhf](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API5%20Linux%20armhf)
- [Linux i386](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API5%20Linux%20i386)

### GitHub
- [Release](https://github.com/qiangqiang101/OpenRGBPixelScreenPlugin/releases)

## OpenRGB 1.0 RC - 1.0 RC3 (Plugin API Version 4)
### Gitlab
- [Windows 86](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API4%20Windows%20x86)
- [Windows 64](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API4%20Windows%20x64)
- [Linux amd64](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API4%20Linux%20amd64)
- [Linux arm64](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API4%20Linux%20arm64)
- [Linux armhf](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API4%20Linux%20armhf)
- [Linux i386](https://gitlab.com/OpenRGBDevelopers/OpenRGBPixelScreenPlugin/-/jobs/artifacts/main/download?job=API4%20Linux%20i386)

### GitHub
- [Release](https://github.com/qiangqiang101/OpenRGBPixelScreenPlugin/releases)

# ⚙️ Settings
## 🕔 Time / Clock formats
The configuration accepts standard date/time format tokens like hh:mm:ss aa.

<table>
  <tr>
    <td><b>Format</b></td>
    <td><b>Description</b></td>
    <td><b>Example</b></td>
  </tr>
  <tr>
    <td>d</td>
    <td>Date</td>
    <td>1</td>
  </tr>
  <tr>
    <td>dd</td>
    <td>Date with leading zero</td>
    <td>01</td>
  </tr>
  <tr>
    <td>ddd</td>
    <td>Short day name abbreviation (Sun to Sat)</td>
    <td>Tue</td>
  </tr>
  <tr>
    <td>dddd</td>
    <td>Complete weekday name (Sunday to Saturday)</td>
    <td>Tuesday</td>
  </tr>
  <tr>
    <td>M</td>
    <td>Month</td>
    <td>3</td>
  </tr>
  <tr>
    <td>MM</td>
    <td>Month with leading zero</td>
    <td>03</td>
  </tr>
  <tr>
    <td>MMM</td>
    <td>Short month name abbreviation (Jan to Dec)</td>
    <td>Mar</td>
  </tr>
  <tr>
    <td>MMMM</td>
    <td>Full month name (January to December)</td>
    <td>March</td>
  </tr>
  <tr>
    <td>yy</td>
    <td>2-digits year</td>
    <td>24</td>
  </tr>
  <tr>
    <td>yyyy</td>
    <td>full year</td>
    <td>2024</td>
  </tr>
  <tr>
    <td>h</td>
    <td>12-hour</td>
    <td>8</td>
  </tr>
  <tr>
    <td>hh</td>
    <td>12-hour with leading zero</td>
    <td>08</td>
  </tr>
  <tr>
    <td>H</td>
    <td>24-hour</td>
    <td>20</td>
  </tr>
  <tr>
    <td>HH</td>
    <td>24-hour with leading zero</td>
    <td>20</td>
  </tr>
  <tr>
    <td>m</td>
    <td>Minute</td>
    <td>5</td>
  </tr>
  <tr>
    <td>mm</td>
    <td>Minute with leading zero</td>
    <td>05</td>
  </tr>
  <tr>
    <td>s</td>
    <td>Second</td>
    <td>3</td>
  </tr>
  <tr>
    <td>ss</td>
    <td>Second with leading zero</td>
    <td>03</td>
  </tr>
  <tr>
    <td>t or a</td>
    <td>A/P</td>
    <td>P</td>
  </tr>
  <tr>
    <td>tt or aa</td>
    <td>AM/PM</td>
    <td>PM</td>
  </tr>
</table>

## 🍄 Pixel Art
Pixel Art is an Array of ones and zeroes in an Array, One represents light on and Zero represents light off. Each group of Ones and Zeroes is equals to each row on your Matrix.

For example: Dino on my 16x16 Matrix
```
[
[0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0], 
[0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1], 
[0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1], 
[0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1], 
[0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0], 
[0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0], 
[1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0], 
[1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0], 
[1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0], 
[0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0], 
[0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0], 
[0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0], 
[0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0], 
[0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0], 
[0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0], 
[0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
]
```

Another example: On Air on my 32x8 Matrix
```
[
[0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], 
[0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0.5, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0.5, 0, 1, 1, 1, 1, 1, 1], 
[1, 0.5, 0.5, 0.5, 0.5, 0.5, 1, 0, 1, 1, 0, 0, 0, 1, 0.5, 0, 1, 0.5, 0.5, 0.5, 0.5, 1, 0, 1, 0.5, 0, 1, 0.5, 0.5, 0.5, 0.5, 1], 
[1, 0.5, 0, 0, 0, 0, 1, 0, 1, 0.5, 1, 0, 0, 1, 0.5, 0, 1, 0.5, 0, 0, 0, 1, 0, 1, 0.5, 0, 1, 0.5, 0, 0, 0, 1], 
[1, 0.5, 0, 0, 0, 0, 1, 0, 1, 0.5, 0.5, 1, 0, 1, 0.5, 0, 1, 0.5, 0, 0, 0, 1, 0, 1, 0.5, 0, 1, 1, 1, 1, 1, 1], 
[1, 0.5, 0, 0, 0, 0, 1, 0, 1, 0.5, 0, 0.5, 1, 1, 0.5, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0.5, 0, 1, 0.5, 0.5, 0.5, 1, 0], 
[0, 1, 1, 1, 1, 1, 0, 0, 1, 0.5, 0, 0, 0.5, 1, 0.5, 0, 1, 0.5, 0, 0, 0, 1, 0, 1, 0.5, 0, 1, 0.5, 0, 0, 0, 1], 
[0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
]
```

![PixelArt](pic/pixel.jpg)
Pixels can also have their own color. Use a hex color code in quotes instead of 1, you can mix them in the same matrix:
```
[
[0, "#ff0000", "#ff0000", 0],
["#00ff00", 1, 1, "#00ff00"],
[0, "#0000ff", "#0000ff", 0]
]
```
Zero is off, One uses the Text Color. Numbers in between like 0.5 are dimmed.

To make an animation, put several matrices (frames) of the same size into one more array. Set the speed with Pixel Art Frame Time:
```
[
[[1, 0], [0, 1]],
[[0, 1], [1, 0]]
]
```

I made a simple html page to create pixel art: https://nolliergb.com/tools/pixel-art-painter/

## ↔️ Span Devices
Use several matrices like one continuous matrix. Choose the same group for each device, then set Position from left to right, starting at 1. The device at the lowest position sets the content, colors and speed for the whole group. Padding still belongs to each device.

## 🎤 Spotify Lyrics
Shows the lyrics of the song playing in Spotify, in time with the music. No Spotify login is needed.

1. Play a song in the Spotify desktop app.
2. Set Display Mode to **Spotify Lyrics**.
3. The song title is shown first, then the lyrics when the singing starts.

Good to know:
- Short lines stay still and follow your text alignment. Long lines slide by themselves while they are sung, so Scroll Direction and Scroll Speed are not used for lyrics.
- **When No Music** switches to another mode, such as the clock, when nothing has been playing for 10 minutes. The lyrics return as soon as you play a song. Change the time, or set it to 0 (Never) to turn this off.
- Chinese lyrics use the Chinese font automatically. Japanese kana, Korean and Cyrillic are not supported yet and are left blank.
- If only the song title is shown, LRCLIB probably has no synced lyrics for that song, or it could not be reached.
- Use Span Devices to give the lyrics more room.

Lyrics come from [LRCLIB](https://lrclib.net/), so an internet connection is needed. While this mode is on, the title and artist of the songs you play are sent there to find the lyrics.

Requirements:
- Windows 10 version 1809 or newer
- Linux: `curl` and `playerctl`

### ⏲ Sensor Data
### Requires [Libre Hardware Monitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor) and with Remote Web Server running.

Add your sensors from the Sensor list into Sensor Format, you can combine with normal text and Sensors for example:
```
CPU: [11th Gen Intel Core i5-11400\Load\CPU Total]  [11th Gen Intel Core i5-11400\Temperatures\Core Average]
GPU: [NVIDIA GeForce GTX 1660 SUPER\Load\GPU Core]  [NVIDIA GeForce GTX 1660 SUPER\Temperatures\GPU Core]
```

# 🔨 Build yourself
This repository contains two plugin variants, each built against a different OpenRGB plugin API:

- `API5/` — for OpenRGB 0.9+ / Pipeline / Next (Plugin API 5)
- `API4/` — for OpenRGB 1.0 RC / older builds (Plugin API 4)

Use the matching folder for the OpenRGB version you plan to run.

## Prerequisites

Before building, install:

- Git
- A Qt development environment with `qmake`
- A C++17-capable compiler
- The OpenRGB source code included in this repo under each API folder (`API4/OpenRGB` or `API5/OpenRGB`)

Recommended Qt versions:

- OpenRGB 0.9+ / API 5: Qt 6.8.x
- OpenRGB 1.0 RC / API 4: Qt 5.15.x

### Windows

- Install Qt with the MSVC toolchain and `qmake`
- Install the Visual Studio C++ build tools or a compatible compiler
- Open a Qt-enabled shell (for example, Qt 6 x64 Native Tools Command Prompt or Qt Creator)

### Linux

Install the usual Qt build dependencies, for example:

- Debian/Ubuntu:
  `sudo apt install git build-essential qtcreator qtbase5-dev qtchooser qt5-qmake qtbase5-dev-tools libusb-1.0-0-dev libhidapi-dev pkgconf libmbedtls-dev qttools5-dev-tools`

- Fedora:
  `sudo dnf install automake gcc-c++ git hidapi-devel libusbx-devel mbedtls-devel pkgconf qt5-qtbase-devel qt5-linguist`

For Qt 6-based builds, use the matching Qt 6 development packages instead of the Qt 5 ones.

## Build with Qt Creator (recommended)

1. Clone the repo with submodules:
   `git clone --recurse-submodules https://github.com/qiangqiang101/OpenRGBPixelScreenPlugin.git`
2. Open the matching project file in Qt Creator:
   - `API5/PixelScreenPlugin.pro`
   - or `API4/PixelScreenPlugin.pro`
3. Select the correct Qt kit and compiler for your target.
4. Run `qmake` and then build the project.
5. The plugin output will be generated in the build output directory for that kit.

## Build from the command line

### API 5 build example

```bash
cd API5
qmake PixelScreenPlugin.pro
make -j$(nproc)
```

### API 4 build example

```bash
cd API4
qmake PixelScreenPlugin.pro
make -j$(nproc)
```

### Windows (MSVC)

```bat
cd API5
qmake PixelScreenPlugin.pro
nmake
```

or:

```bat
cd API4
qmake PixelScreenPlugin.pro
nmake
```

## Install / use the plugin

After building, copy the generated plugin library into your OpenRGB plugins directory or use the plugin manager in OpenRGB to load it.

For Linux, the project is set up for installation into a standard OpenRGB plugin path when using `make install` with an appropriate `PREFIX` value:

```bash
make install PREFIX=/usr
```

On Windows, the plugin is typically loaded from the build output folder or copied into the OpenRGB plugin directory used by your installed OpenRGB build.

## Notes

- The project files automatically generate metadata such as version info and API version at build time.
- The plugin source uses the bundled OpenRGB SDK in the `OpenRGB/` folder inside each API directory, so you should build the matching API folder for the OpenRGB version you want to target.
- If you are unsure which API to use, choose `API5` for newer OpenRGB builds and `API4` for older/RC builds.
