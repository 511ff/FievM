#include "GlobalKeyboardInput.hpp"
#include <Windows.h>
#include <queue>
#include <mutex>
#include <atomic>

std::queue<wchar_t> GlobalKeyboardInput::s_charQueue;
std::queue<std::tuple<UINT, WPARAM, LPARAM>> GlobalKeyboardInput::s_keyEventQueue;
std::mutex GlobalKeyboardInput::s_mutex;
HHOOK GlobalKeyboardInput::s_hHook = nullptr;
std::atomic<bool> GlobalKeyboardInput::enabled = false;

LRESULT CALLBACK GlobalKeyboardInput::LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && enabled) {
        KBDLLHOOKSTRUCT* p = (KBDLLHOOKSTRUCT*)lParam;
        // Solo teclas normales (no mouse)
        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            BYTE keyboardState[256];
            GetKeyboardState(keyboardState);
            WCHAR unicode[4] = {0};
            UINT scanCode = p->scanCode;
            HKL layout = GetKeyboardLayout(0);
            int result = ToUnicodeEx(p->vkCode, scanCode, keyboardState, unicode, 4, 0, layout);
            if (result > 0) {
                std::lock_guard<std::mutex> lock(s_mutex);
                s_charQueue.push(unicode[0]);
            }
        }
        {
            std::lock_guard<std::mutex> lock(s_mutex);
            s_keyEventQueue.push(std::make_tuple(wParam, p->vkCode, p->scanCode));
        }
    }
    return CallNextHookEx(s_hHook, nCode, wParam, lParam);
}

void GlobalKeyboardInput::InstallHook() {
    if (!s_hHook) {
        enabled = true;
        s_hHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
    }
}

void GlobalKeyboardInput::RemoveHook() {
    enabled = false;
    if (s_hHook) {
        UnhookWindowsHookEx(s_hHook);
        s_hHook = nullptr;
    }
}

bool GlobalKeyboardInput::GetChar(wchar_t& outChar) {
    std::lock_guard<std::mutex> lock(s_mutex);
    if (!s_charQueue.empty()) {
        outChar = s_charQueue.front();
        s_charQueue.pop();
        return true;
    }
    return false;
}

bool GlobalKeyboardInput::GetKeyEvent(UINT& outMsg, WPARAM& outWParam, LPARAM& outLParam) {
    std::lock_guard<std::mutex> lock(s_mutex);
    if (!s_keyEventQueue.empty()) {
        auto tup = s_keyEventQueue.front();
        s_keyEventQueue.pop();
        outMsg = std::get<0>(tup);
        outWParam = std::get<1>(tup);
        outLParam = std::get<2>(tup);
        return true;
    }
    return false;
}

void GlobalKeyboardInput::Clear() {
    std::lock_guard<std::mutex> lock(s_mutex);
    while (!s_charQueue.empty()) s_charQueue.pop();
    while (!s_keyEventQueue.empty()) s_keyEventQueue.pop();
}
