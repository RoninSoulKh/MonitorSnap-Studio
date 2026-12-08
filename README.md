<p align="center">
  <img src="assets/icons/icon.png" alt="MonitorSnap Studio" width="110">
</p>

<h1 align="center">MonitorSnap Studio</h1>

<p align="center">
  <strong>Your screen. Your data. Your control.</strong>
</p>

<p align="center">
  Lightweight, privacy-focused screenshot editor and screen recorder for Windows.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/version-1.8.4.1217-EF5038?style=flat-square" alt="Version">
  <img src="https://img.shields.io/badge/platform-Windows%2010%20%2F%2011-0078D4?style=flat-square" alt="Platform">
  <img src="https://img.shields.io/badge/language-C-A8B9CC?style=flat-square" alt="Language">
  <img src="https://img.shields.io/badge/architecture-x64-555555?style=flat-square" alt="Architecture">
  <img src="https://img.shields.io/badge/privacy-Offline%20First-2EA043?style=flat-square" alt="Privacy">
  <img src="https://img.shields.io/badge/telemetry-None-2EA043?style=flat-square" alt="Telemetry">
</p>

<p align="center">
  <a href="#overview">Overview</a> ·
  <a href="#screenshots">Screenshots</a> ·
  <a href="#features">Features</a> ·
  <a href="#installation">Installation</a> ·
  <a href="#privacy">Privacy</a> ·
  <a href="#roadmap">Roadmap</a>
</p>

---

## Overview

**MonitorSnap Studio** is a native Windows application designed for screen capture, image annotation and screen recording.

Built with simplicity, performance and privacy in mind, MonitorSnap provides a customizable workspace without requiring an internet connection, user account or cloud storage.

One of its distinctive features is automatic monitor identification, allowing users to include the name of the captured display directly in their screenshots.

## Screenshots

<p align="center">
  <img src="assets/screenshots/monitor1.png" alt="MonitorSnap Studio workspace" width="90%">
</p>

<p align="center">
  <img src="assets/screenshots/monitor2.png" alt="MonitorSnap Studio preview" width="90%">
</p>

## Features

### Screen Capture

- Full-screen, region and window capture.
- Multi-monitor support.
- Automatic monitor identification.
- Custom monitor names saved individually for each display.
- Optional monitor caption on screenshots.
- Configurable capture delay.
- Customizable global keyboard shortcuts.
- Background operation through the system tray.

### Screenshot Editor

- Cropping and image composition.
- Arrows, lines and freehand drawing.
- Rectangles and ellipses.
- Adjustable stroke thickness.
- Shape fill and transparency.
- Custom color palette.
- Adjustable pixelation intensity.
- Inline text editing.
- Bold, italic and underlined text.
- Editable annotation position and size.
- Additional screenshot and image layers.
- Undo history.
- Clipboard integration.

### Image Export

| Format | Extension |
|--------|-----------|
| PNG | `.png` |
| JPEG | `.jpg` |
| Bitmap | `.bmp` |
| TIFF | `.tiff` |
| GIF | `.gif` |

### Screen Recording

- Screen recording with live preview.
- Configurable target frame rate from 10 to 60 FPS.
- 720p and 1080p recording options.
- AVI/MJPEG video output.
- System audio recording.
- Microphone recording.
- Independent audio controls.
- Real-time recording indicator.
- Recording duration and measured FPS.

Actual recording performance depends on available hardware and system resources.

### Customization

- Three interface themes.
- Six accent colors.
- Custom selection borders.
- Adjustable selection opacity.
- Built-in selection patterns.
- Custom background images for screen selection.
- Tiled and stretched image modes.
- Four interchangeable application icons.

Custom selection backgrounds are preview-only and are not included in the final captured image.

### Application Icons

| Original | Obsidian | Cobalt | Mono |
|:--------:|:--------:|:------:|:----:|
| <img src="assets/icons/fold-original.svg" width="64"> | <img src="assets/icons/fold-obsidian.svg" width="64"> | <img src="assets/icons/fold-cobalt.svg" width="64"> | <img src="assets/icons/fold-mono.svg" width="64"> |

The running application's icon can be changed independently of its interface theme.

### Supported Languages

| Language | Status |
|----------|--------|
| English | Supported |
| Українська | Supported |
| Deutsch | Supported |
| Polski | Supported |

The application and installer both support language selection.

## Installation

### System Requirements

- Windows 10 or Windows 11.
- 64-bit processor.
- No additional application runtime required.
- Internet connection is not required.

### Standard Installer

Run:

```text
MonitorSnap-Studio-1.8.4.1217-Setup.exe
```

Installation options include:

- Custom installation directory.
- Desktop shortcut.
- Start Menu integration.
- Automatic startup with Windows.
- Launch after installation.
- Installation language selection.

The installer supports per-user installation without requiring administrator privileges for the default installation directory.

### Portable Version

Alternatively, launch:

```text
MonitorSnap-Studio-1.8.4.1217.exe
```

No installation is required.

Before installing or launching a newer version, exit the previous running instance through the system tray.

> **Note:** Current builds are not digitally signed. Windows SmartScreen may display a publisher or reputation warning. Verify the origin of the executable and inspect the source code before running it.

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `Ctrl + F9` | Capture and copy to clipboard |
| `Ctrl + F10` | Capture, save PNG and copy |
| `Ctrl + F11` | Start or stop recording |
| `Ctrl + Z` | Undo |
| `Delete` | Delete selected annotation |
| `Enter` | Confirm inserted image |
| `Esc` | Cancel selection or active tool |

Global shortcuts can be customized in the application settings.

## Monitor Identification

MonitorSnap uses Windows display information to identify connected monitors.

The application follows this priority:

1. User-defined monitor name.
2. Windows display model name.
3. Recognized manufacturer identifier.
4. Default hardware identifier.

If a monitor does not provide its commercial name, users can manually specify one.

Custom names are stored locally and associated with individual displays.

## Privacy

**Your screenshots belong to you.**

MonitorSnap Studio is designed around local processing and user control.

The current release includes:

- No telemetry.
- No analytics.
- No advertising.
- No cloud storage integration.
- No user registration.
- No automatic screenshot uploads.
- No background network requests.
- No internet-dependent capture or editing features.

Screenshots, recordings and preferences are stored locally.

### Default Storage

Captures and recordings:

```text
%USERPROFILE%\Pictures\MonitorSnap\
```

Application settings:

```text
%LOCALAPPDATA%\MonitorSnap\settings.ini
```

Windows clipboard synchronization, if enabled by the user, is controlled independently by the operating system.

For sensitive environments, follow your organization's security policies and review the application before deployment. Always verify exported images before sharing sensitive information.

## Technology Stack

| Technology | Purpose |
|------------|---------|
| C | Core application |
| Win32 API | Native Windows integration |
| GDI / GDI+ | Graphics and image processing |
| Windows DisplayConfig | Monitor identification |
| WASAPI | Audio capture |
| Python | Build automation |
| GCC / GNU Binutils | Compilation and linking |
| FFmpeg | Recording validation during testing |

MonitorSnap does not require Electron, .NET or a Python runtime on the end-user computer.

## Project Structure

```text
MonitorSnap-Studio/
│
├── assets/
│   ├── icons/
│   └── screenshots/
│
├── docs/
├── installer/
├── scripts/
│
├── src/
│   ├── app/
│   ├── capture/
│   ├── core/
│   ├── editor/
│   ├── i18n/
│   ├── platform/
│   ├── recording/
│   └── ui/
│
├── tests/
│
├── README.md
├── requirements.txt
└── VERSION
```

The application follows a modular architecture separating screen capture, editing, recording, platform integration and user interface components.

For more information, see [Architecture documentation](docs/architecture.md).

## Build from Source

Build on an x86-64 Linux environment or WSL with Python 3, GCC and GNU Binutils supporting `i386pep`.

Install the build dependencies:

```bash
python3 -m pip install -r requirements.txt
```

Build the application and installer:

```bash
python3 scripts/build.py
```

Build only the portable executable:

```bash
python3 scripts/build.py --target app
```

Compiled executables are generated in:

```text
dist/
```

Intermediate files are stored in:

```text
build/
```

Application and installer version information is managed through the `VERSION` file.

## Testing

Run automated tests after building:

```bash
python3 scripts/test.py
```

The test suite includes simulated Win32 API validation for:

- Application startup.
- Monitor identification.
- Monitor name persistence.
- Screenshot capture.
- Image editing.
- Image export.
- Screen recording.
- Audio configuration.
- Language selection.
- Application icon customization.
- Installer navigation.
- Uninstallation.

Real-world Windows testing remains necessary for hardware compatibility, visual quality and performance.

## Roadmap

### Completed

- [x] Screen capture
- [x] Multi-monitor support
- [x] Automatic monitor identification
- [x] Custom monitor captions
- [x] Screenshot editor
- [x] Editable annotations
- [x] Screen recording
- [x] System audio and microphone capture
- [x] Multiple image formats
- [x] Custom keyboard shortcuts
- [x] Application themes
- [x] Interchangeable application icons
- [x] Multilingual interface
- [x] Windows installer
- [x] Portable edition
- [x] Modular source architecture

### Planned

- [ ] Optional GitHub update integration
- [ ] Release notifications and changelogs
- [ ] Per-version update notification controls
- [ ] Authenticated update packages
- [ ] Advanced image editing workspace
- [ ] Standard and PRO workspace modes
- [ ] Advanced layer management
- [ ] Masks and blending modes
- [ ] Color correction and curves
- [ ] Editable project files
- [ ] Further performance optimization

All core application features are intended to remain available offline.

The planned PRO workspace is intended as an advanced editing mode, not a paid subscription.

## Documentation

- [Architecture](docs/architecture.md)
- [Usage and technical details](docs/usage.txt)

## License

License selection is pending.

## Project Status

MonitorSnap Studio is under active development.

Current version: **1.8.4.1217**

---

<p align="center">
  <img src="assets/icons/icon.png" width="48" alt="MonitorSnap Studio">
</p>

<p align="center">
  <strong>MonitorSnap Studio</strong>
</p>

<p align="center">
  Capture freely. Edit locally. Stay in control.
</p>