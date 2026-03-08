#include <windows.h>
#include <cwchar>

#define HOTKEY_ID 1

static void SimulateKeyCombo(WORD vk, WORD mod) {
    INPUT inputs[4] = {};
    int idx = 0;

    // Press modifier
    inputs[idx].type = INPUT_KEYBOARD;
    inputs[idx].ki.wVk = mod;
    idx++;

    // Press key
    inputs[idx].type = INPUT_KEYBOARD;
    inputs[idx].ki.wVk = vk;
    idx++;

    // Release key
    inputs[idx].type = INPUT_KEYBOARD;
    inputs[idx].ki.wVk = vk;
    inputs[idx].ki.dwFlags = KEYEVENTF_KEYUP;
    idx++;

    // Release modifier
    inputs[idx].type = INPUT_KEYBOARD;
    inputs[idx].ki.wVk = mod;
    inputs[idx].ki.dwFlags = KEYEVENTF_KEYUP;
    idx++;

    SendInput(idx, inputs, sizeof(INPUT));
}

static void ReleaseModifiers() {
    INPUT inputs[3] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;
    inputs[0].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_MENU;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = 'U';
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(3, inputs, sizeof(INPUT));
}

static void ConvertSelectionToUppercase() {
    // Release Ctrl+Alt+U so they don't interfere with Ctrl+C / Ctrl+V
    ReleaseModifiers();
    Sleep(50);

    // Clear clipboard first so we can detect if Ctrl+C actually copied something
    if (OpenClipboard(nullptr)) {
        EmptyClipboard();
        CloseClipboard();
    }

    // Copy selected text (Ctrl+C)
    SimulateKeyCombo('C', VK_CONTROL);
    Sleep(150);

    // Open clipboard
    if (!OpenClipboard(nullptr)) {
        Sleep(100);
        if (!OpenClipboard(nullptr))
            return;
    }

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (!hData) {
        // Ctrl+C didn't copy anything — no text was selected
        CloseClipboard();
        return;
    }

    wchar_t* pText = static_cast<wchar_t*>(GlobalLock(hData));
    if (!pText) {
        CloseClipboard();
        return;
    }

    size_t len = wcslen(pText);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, (len + 1) * sizeof(wchar_t));
    if (!hMem) {
        GlobalUnlock(hData);
        CloseClipboard();
        return;
    }

    wchar_t* pConverted = static_cast<wchar_t*>(GlobalLock(hMem));
    if (!pConverted) {
        GlobalUnlock(hData);
        GlobalFree(hMem);
        CloseClipboard();
        return;
    }

    wmemcpy(pConverted, pText, len + 1);

    // Check if text is already all uppercase — if so, convert to lowercase instead
    bool allUpper = true;
    for (size_t i = 0; i < len; i++) {
        if (IsCharLowerW(pText[i])) {
            allUpper = false;
            break;
        }
    }

    if (allUpper)
        CharLowerBuffW(pConverted, static_cast<DWORD>(len));
    else
        CharUpperBuffW(pConverted, static_cast<DWORD>(len));

    GlobalUnlock(hData);
    GlobalUnlock(hMem);

    // Replace clipboard contents
    EmptyClipboard();
    SetClipboardData(CF_UNICODETEXT, hMem);
    CloseClipboard();

    // Paste (Ctrl+V)
    SimulateKeyCombo('V', VK_CONTROL);
}

static void RegisterAutoStart() {
    wchar_t exePath[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, exePath, MAX_PATH))
        return;

    HKEY hKey;
    LONG result = RegOpenKeyExW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",
        0, KEY_READ | KEY_WRITE, &hKey);
    if (result != ERROR_SUCCESS)
        return;

    // Check if already registered with the correct path
    wchar_t existing[MAX_PATH] = {};
    DWORD size = sizeof(existing);
    DWORD type = 0;
    result = RegQueryValueExW(hKey, L"QuickCase", nullptr, &type,
                              reinterpret_cast<BYTE*>(existing), &size);

    if (result != ERROR_SUCCESS || wcscmp(existing, exePath) != 0) {
        // Set or update the registry value
        RegSetValueExW(hKey, L"QuickCase", 0, REG_SZ,
                       reinterpret_cast<const BYTE*>(exePath),
                       static_cast<DWORD>((wcslen(exePath) + 1) * sizeof(wchar_t)));
    }

    RegCloseKey(hKey);
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int) {
    RegisterAutoStart();

    if (!RegisterHotKey(nullptr, HOTKEY_ID, MOD_CONTROL | MOD_ALT, 'U')) {
        MessageBoxW(nullptr, L"Failed to register hotkey Ctrl+Alt+U.\nAnother instance may be running.",
                     L"QuickCase", MB_ICONERROR);
        return 1;
    }

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        if (msg.message == WM_HOTKEY && msg.wParam == HOTKEY_ID) {
            ConvertSelectionToUppercase();
        }
    }

    UnregisterHotKey(nullptr, HOTKEY_ID);
    return 0;
}
