# MonitorSnap Studio — architecture

Version 1.8.4.1217. The modular structure introduced in 1.8.3 is preserved.
Display enumeration and per-monitor aliases live in src/capture/monitors.c.
The CCD ABI is declared in src/platform/display_config.h. Aliases are saved
under [MonitorNames] in settings.ini, using local hashes of monitor interface paths.

## Repository layout

| Directory / file | Responsibility |
| --- | --- |
| `src/app/` | Native entry point, window events, tray operations, application lifecycle, hotkeys |
| `src/core/` | Shared state, types, preferences, theme selection and low-level utilities |
| `src/capture/` | Monitor and window selection, region overlay, bitmap capture, clipboard and export |
| `src/editor/` | Canvas, annotation objects, text, image imports, undo history, palette and tool properties |
| `src/recording/` | Screen recording, WASAPI audio, AVI output, REC preview and HUD |
| `src/ui/` | Render workspace and settings, native GDI/GDI+ drawing helpers |
| `src/platform/` | Win32 ABI types and import declarations |
| `src/i18n/` | Built-in EN / UK / DE / PL interface text |
| `installer/` | Independent per-user installer and installer localization |
| `assets/icons/` | Original Fold SVG, ICO and PNG artwork |
| `scripts/` | Build, PE/COFF conversion, version/icon resources, DLL imports, asset generation and test runner |
| `tests/` | Simulated Win32 regression harnesses and synthetic JPEG fixture |
| `docs/` | Architecture and detailed usage / limitations |
| `VERSION` | Single build version, used by generated UI and resource version metadata |
| `requirements.txt` | Python build dependency (Pillow) |
| `build/` | Generated objects, generated headers, mock executables, logs and test outputs (not source) |
| `dist/` | Generated portable and installer executables (not source) |

## Runtime flow

```mermaid
flowchart TD
    Input["Window events / hotkeys"] --> Capture["Capture"]
    Capture --> Canvas["Editor canvas"]
    Canvas --> Export["Clipboard / image export"]
    Capture --> Record["Recording + local audio"]
    Record --> Video["Local AVI file"]
```

Preferences are read at startup and saved to the existing local INI path.
The installer writes the selected language into that same file. Interface
text is embedded in the executable; no downloads are needed.

## Build and linking

Each C file under src is a separate translation unit with a separate object
file. Private functions remain static; cross-module functions are declared in
core/internal.h, and shared application state is declared in core/state.h.
The current Linux-based build merges the relocatable ELF objects and converts
them to COFF before linking a native Win64 GUI executable against Windows DLLs.
This preserves the existing toolchain, rather than introducing a runtime
framework. Imported symbols must be in the explicit DLL map. The installer
has its own compilation and embeds the matching freshly built app.

The Python build and tests are developer tools only; the resulting Windows
executables do not require Python, Pillow or FFmpeg on the user's PC.
No .env file or credentials are needed for this release.

## Boundaries and future work

- The shared-state header is an intentional transitional boundary. This
  refactor does not yet encapsulate the complete editor model or replace
  globals with independent contexts. A later change can move narrowly
  owned state into each module and expose typed interfaces.
- Recording and audio are in one module today because the audio muxing and
  lifecycle are tightly coupled. Separate audio/AVI interfaces are a useful
  future improvement.
- Keep capture, editing, storage, localization and preferences offline.
  If update checks are added, put them in a separate optional module with
  no access to screen, clipboard, microphone or saved media data.
- Do not commit generated build/dist files, user settings, recordings,
  credentials or test outputs when preparing the Git repository.
- No license or public repository has been selected. Do not infer one.
- The simulated tests verify logic and API routing, not native Windows visuals,
  device performance or hardware compatibility.
