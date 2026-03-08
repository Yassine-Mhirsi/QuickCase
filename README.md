# QuickCase

A lightweight Windows utility that toggles the case of selected text anywhere using a global keyboard shortcut.

## How It Works

1. Select text in any application
2. Press **Ctrl + Alt + U**
3. The selected text toggles between UPPERCASE and lowercase

Works in any app — Notepad, browsers, IDEs, chat apps, Word, etc.

## Features

- **Global hotkey** — works across all Windows applications
- **Case toggle** — lowercase becomes UPPERCASE, UPPERCASE becomes lowercase
- **Auto-start** — registers itself to launch on Windows startup automatically
- **Zero UI** — runs silently in the background
- **Portable** — single `.exe`, no installer, no dependencies

## Requirements

- Windows 10 / 11 (x64)

## Build

Requires [MSYS2](https://www.msys2.org/) with the UCRT64 toolchain:

```bash
./build.sh
```

Or manually:

```bash
g++ main.cpp -o QuickCase.exe -municode -mwindows -luser32 -lkernel32 -ladvapi32
```

## Usage

Run `QuickCase.exe`. It starts silently in the background and registers `Ctrl+Alt+U` as a global hotkey.

To stop it, end the `QuickCase.exe` process from Task Manager.

## How It Works (Technical)

1. Registers a global hotkey via `RegisterHotKey()`
2. On trigger, releases modifier keys and simulates `Ctrl+C` to copy selected text
3. Reads the clipboard, detects the current case, and converts accordingly
4. Writes the converted text back to the clipboard
5. Simulates `Ctrl+V` to paste the result

## License

MIT
