#pragma once
#include <Windows.h>
#include <queue>
#include <mutex>
#include <atomic>

class GlobalKeyboardInput {
public:
    static void InstallHook();
    static void RemoveHook();
    static bool GetChar(wchar_t& outChar);
    static bool GetKeyEvent(UINT& outMsg, WPARAM& outWParam, LPARAM& outLParam);
    static void Clear();
    static std::atomic<bool> enabled;
private:
    static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
    static HHOOK s_hHook;
    static std::queue<wchar_t> s_charQueue;
    static std::queue<std::tuple<UINT, WPARAM, LPARAM>> s_keyEventQueue;
    static std::mutex s_mutex;
};
