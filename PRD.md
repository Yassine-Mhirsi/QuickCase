# PRD — Global Case Converter (Windows)

Name: QuickCase

## 1. Product Overview

**Product Name:** WinCaseToggle
**Type:** Background Windows utility
**Language:** C++
**Framework:** Native WinAPI
**Compiler:** GCC (MSYS2 UCRT64)
**Target Platform:** Windows 10 / Windows 11

### Purpose

Provide a **global keyboard shortcut** that converts the **currently selected text to UPPERCASE** anywhere in Windows applications.

Example workflow:

1. User selects text in any application.
2. User presses **Ctrl + Alt + U**.
3. Tool:

   * copies selection
   * converts to uppercase
   * replaces the selection.

Example:

```
Input:
hello world

After Ctrl+Alt+U:
HELLO WORLD
```

---

# 2. Goals

### Primary Goal

Create a **native Windows executable** that:

* Runs in background
* Registers a **global hotkey**
* Works in **all applications**
* Converts **selected text to uppercase**

### Secondary Goals

* Minimal CPU usage
* No UI required
* Single portable `.exe`
* No dependencies
* Instant response (<50ms)

---

# 3. Non-Goals

Not included in v1:

* lowercase conversion
* title case
* system tray UI
* configuration
* installer
* multiple shortcuts

These may be added in future versions.

---

# 4. User Stories

### Story 1 — Basic Use

**As a user**
I want to press **Ctrl + Alt + U**
So that the selected text becomes uppercase.

---

### Story 2 — Universal Support

**As a user**
I want the shortcut to work in:

* editors
* browsers
* chat apps
* IDEs

Examples:

* Visual Studio Code
* Notepad
* Google Chrome
* Microsoft Word

---

### Story 3 — Background Operation

**As a user**
I want the tool to run quietly in the background
So that I never need to open a UI.

---

# 5. Functional Requirements

## FR1 — Global Hotkey

The application must register:

```
CTRL + ALT + U
```

Implementation:

WinAPI function:

```
RegisterHotKey()
```

Parameters:

```
MOD_CONTROL | MOD_ALT
'U'
```

---

## FR2 — Hotkey Listener

The program must run a **Windows message loop**.

Listen for:

```
WM_HOTKEY
```

When triggered → execute case conversion workflow.

---

## FR3 — Copy Selected Text

Simulate:

```
Ctrl + C
```

Implementation:

```
SendInput()
```

Delay:

```
50–100ms
```

Purpose:

Allow clipboard to update.

---

## FR4 — Clipboard Read

Access Windows clipboard:

```
OpenClipboard()
GetClipboardData(CF_UNICODETEXT)
```

Data must be read as:

```
wchar_t*
```

---

## FR5 — Convert to Uppercase

Convert the string.

Options:

### Option A (recommended)

```
CharUpperBuffW()
```

### Option B

Manual loop:

```
towupper()
```

---

## FR6 — Replace Clipboard

Steps:

1. `EmptyClipboard()`
2. `GlobalAlloc()`
3. `SetClipboardData(CF_UNICODETEXT)`

---

## FR7 — Paste Replacement

Simulate:

```
Ctrl + V
```

Using:

```
SendInput()
```

---

# 6. Non-Functional Requirements

## Performance

| Metric         | Target |
| -------------- | ------ |
| CPU usage      | <0.1%  |
| Memory         | <5 MB  |
| Execution time | <50 ms |

---

## Reliability

Must handle cases:

* clipboard empty
* no text selected
* clipboard locked

Behavior:

Fail silently.

---

## Compatibility

Supported:

* Windows 10
* Windows 11

Architecture:

```
x64
```

---

# 7. System Architecture

```
+----------------------+
| WinCaseToggle.exe    |
+----------------------+
           |
           v
   RegisterHotKey()
           |
           v
     Message Loop
           |
           v
      WM_HOTKEY
           |
           v
  +-------------------+
  | Case Workflow     |
  +-------------------+
      |        |
      v        v
 Send Ctrl+C   Read Clipboard
      |        |
      v        v
   Convert To Uppercase
           |
           v
   Write Clipboard
           |
           v
      Send Ctrl+V
```

---

# 8. Program Lifecycle

### Startup

1. Start executable
2. Register global hotkey
3. Enter message loop

---

### Runtime

Wait for:

```
WM_HOTKEY
```

Execute case conversion.

---

### Shutdown

User closes console or terminates process.

Future improvement:

* tray icon
* graceful exit.

---

# 9. Error Handling

| Case                    | Behavior        |
| ----------------------- | --------------- |
| Clipboard locked        | retry once      |
| No text selected        | do nothing      |
| Clipboard not text      | ignore          |
| Memory allocation fails | abort operation |

---

# 10. Security Considerations

The application:

* reads clipboard
* writes clipboard
* simulates keyboard input

Risks:

* antivirus false positives
* clipboard race conditions

Mitigation:

* minimal privileges
* no networking
* open source code.

---

# 11. Build Requirements

Environment:

```
MSYS2 UCRT64
gcc 15.2
```

Compile command:

```
g++ main.cpp -o WinCaseToggle.exe -municode -mwindows
```

Required libraries:

```
user32
kernel32
```

Example:

```
g++ main.cpp -o WinCaseToggle.exe -municode -mwindows -luser32 -lkernel32
```

---

# 12. File Structure

```
WinCaseToggle/
│
├── main.cpp
├── README.md
└── build.sh
```

---

# 13. Testing Plan

### Test Case 1

Input:

```
hello
```

Expected:

```
HELLO
```

---

### Test Case 2

Input:

```
Hello World
```

Expected:

```
HELLO WORLD
```

---

### Test Case 3

No text selected.

Expected:

```
No change
```

---

### Test Case 4

Large text.

Expected:

```
Converted correctly
```

---

# 14. Acceptance Criteria

The product is complete when:

✔ Pressing **Ctrl+Alt+U** converts selected text to uppercase
✔ Works in **Notepad, browsers, editors**
✔ Runs in background
✔ Single `.exe`
✔ No UI required

