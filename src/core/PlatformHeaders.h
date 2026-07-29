#ifndef GAMEOVERLAY_PLATFORM_HEADERS_H
#define GAMEOVERLAY_PLATFORM_HEADERS_H

// ==============================================================================
// GameOverlay Pro — PlatformHeaders.h
// Единый платформенный заголовочный файл. Под Windows подключает реальные
// заголовки WinAPI, DirectX 11, DWM, PDH.
// На Linux (или при GAMEOVERLAY_MOCK_WINAPI) предоставляет совместимые типы и
// заглушки для модульного тестирования без привязки к ОС.
// ==============================================================================

#if !defined(GAMEOVERLAY_MOCK_WINAPI) && (defined(_WIN32) || defined(GAMEOVERLAY_WIN32))
    #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
    #endif
    #include <windows.h>
    #include <d3d11.h>
    #include <dxgi.h>
    #include <dwmapi.h>
    #include <pdh.h>
    #include <pdhmsg.h>
    #include <psapi.h>
    #include <shellapi.h>
#else
    // ==============================================================================
    // Кроссплатформенные определения типов для тестирования (Mock WinAPI & DX11)
    // ==============================================================================
    #include <cstdint>
    #include <string>
    #include <vector>

    #ifndef CALLBACK
    #define CALLBACK
    #endif

    typedef void* HWND;
    typedef void* HINSTANCE;
    typedef void* HMONITOR;
    typedef void* HDC;
    typedef void* HANDLE;
    typedef void* HGDIOBJ;
    typedef void* HBRUSH;
    typedef unsigned int UINT;
    typedef unsigned long DWORD;
    typedef unsigned long long ULONGLONG;
    typedef long LONG;
    typedef int BOOL;
    typedef unsigned char BYTE;
    typedef uintptr_t WPARAM;
    typedef intptr_t LPARAM;
    typedef intptr_t LRESULT;
    typedef uint32_t COLORREF;

    #ifndef TRUE
    #define TRUE 1
    #define FALSE 0
    #endif

    // WinAPI флаги окна
    const DWORD WS_EX_LAYERED     = 0x00080000;
    const DWORD WS_EX_TRANSPARENT = 0x00000020;
    const DWORD WS_EX_TOPMOST     = 0x00000008;
    const DWORD WS_EX_TOOLWINDOW  = 0x00000080;
    const DWORD WS_POPUP          = 0x80000000;
    const DWORD WS_VISIBLE        = 0x10000000;

    const int GWL_EXSTYLE = -20;
    const int GWL_STYLE   = -16;

    const UINT MOD_ALT     = 0x0001;
    const UINT MOD_CONTROL = 0x0002;
    const UINT MOD_SHIFT   = 0x0004;
    const UINT MOD_WIN     = 0x0008;
    const UINT MOD_NOREPEAT= 0x4000;

    const DWORD WDA_NONE    = 0x00000000;
    const DWORD WDA_MONITOR = 0x00000001;
    const DWORD WDA_EXCLUDEFROMCAPTURE = 0x00000011;

    struct RECT {
        LONG left = 0;
        LONG top = 0;
        LONG right = 1920;
        LONG bottom = 1080;
    };

    struct POINT {
        LONG x = 0;
        LONG y = 0;
    };

    struct MSG {
        HWND hwnd = nullptr;
        UINT message = 0;
        WPARAM wParam = 0;
        LPARAM lParam = 0;
        DWORD time = 0;
        POINT pt = {0, 0};
    };

    struct WNDCLASSEXA {
        UINT cbSize = sizeof(WNDCLASSEXA);
        UINT style = 0;
        void* lpfnWndProc = nullptr;
        int cbClsExtra = 0;
        int cbWndExtra = 0;
        HINSTANCE hInstance = nullptr;
        void* hIcon = nullptr;
        void* hCursor = nullptr;
        HBRUSH hbrBackground = nullptr;
        const char* lpszMenuName = nullptr;
        const char* lpszClassName = nullptr;
        void* hIconSm = nullptr;
    };

    struct MONITORINFO {
        DWORD cbSize = sizeof(MONITORINFO);
        RECT rcMonitor;
        RECT rcWork;
        DWORD dwFlags = 0;
    };

    // DirectX 11 Mock типы
    struct ID3D11Device {
        virtual ~ID3D11Device() = default;
        virtual void Release() {}
    };
    struct ID3D11DeviceContext {
        virtual ~ID3D11DeviceContext() = default;
        virtual void Release() {}
    };
    struct IDXGISwapChain {
        virtual ~IDXGISwapChain() = default;
        virtual void Release() {}
        virtual int Present(UINT, UINT) { return 0; }
    };
    struct ID3D11RenderTargetView {
        virtual ~ID3D11RenderTargetView() = default;
        virtual void Release() {}
    };

    // PDH (Performance Data Helper) Mock типы
    typedef void* PDH_HQUERY;
    typedef void* PDH_HCOUNTER;
    typedef long PDH_STATUS;
    const PDH_STATUS ERROR_SUCCESS = 0;

    struct PDH_FMT_COUNTERVALUE {
        DWORD CStatus;
        union {
            long long longValue;
            double doubleValue;
        };
    };
    const DWORD PDH_FMT_DOUBLE = 0x00000200;

    // Структуры GlobalMemoryStatusEx Mock
    struct MEMORYSTATUSEX {
        DWORD dwLength = sizeof(MEMORYSTATUSEX);
        DWORD dwMemoryLoad = 35;
        ULONGLONG ullTotalPhys = 16ULL * 1024 * 1024 * 1024;
        ULONGLONG ullAvailPhys = 10ULL * 1024 * 1024 * 1024;
        ULONGLONG ullTotalPageFile = 20ULL * 1024 * 1024 * 1024;
        ULONGLONG ullAvailPageFile = 14ULL * 1024 * 1024 * 1024;
        ULONGLONG ullTotalVirtual = 128ULL * 1024 * 1024 * 1024;
        ULONGLONG ullAvailVirtual = 120ULL * 1024 * 1024 * 1024;
        ULONGLONG ullAvailExtendedVirtual = 0;
    };

    // Системные заглушки для успешного выполнения в тестах
    inline BOOL GlobalMemoryStatusEx(MEMORYSTATUSEX* lpBuffer) {
        if (lpBuffer) {
            lpBuffer->dwMemoryLoad = 35;
            lpBuffer->ullTotalPhys = 16ULL * 1024 * 1024 * 1024;
            lpBuffer->ullAvailPhys = 10ULL * 1024 * 1024 * 1024;
        }
        return TRUE;
    }

    inline PDH_STATUS PdhOpenQueryA(const char*, DWORD, PDH_HQUERY* phQuery) {
        if (phQuery) *phQuery = (PDH_HQUERY)0x1;
        return ERROR_SUCCESS;
    }
    inline PDH_STATUS PdhAddCounterA(PDH_HQUERY, const char*, DWORD, PDH_HCOUNTER* phCounter) {
        if (phCounter) *phCounter = (PDH_HCOUNTER)0x2;
        return ERROR_SUCCESS;
    }
    inline PDH_STATUS PdhCollectQueryData(PDH_HQUERY) { return ERROR_SUCCESS; }
    inline PDH_STATUS PdhGetFormattedCounterValue(PDH_HCOUNTER, DWORD, DWORD*, PDH_FMT_COUNTERVALUE* pValue) {
        if (pValue) pValue->doubleValue = 18.5; // пример загрузки CPU
        return ERROR_SUCCESS;
    }
    inline PDH_STATUS PdhCloseQuery(PDH_HQUERY) { return ERROR_SUCCESS; }

    inline BOOL SetWindowDisplayAffinity(HWND, DWORD) { return TRUE; }
    inline BOOL RegisterHotKey(HWND, int, UINT, UINT) { return TRUE; }
    inline BOOL UnregisterHotKey(HWND, int) { return TRUE; }
    inline LONG GetWindowLongA(HWND, int) { return WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST; }
    inline LONG SetWindowLongA(HWND, int, LONG) { return 0; }
    inline BOOL SetLayeredWindowAttributes(HWND, COLORREF, BYTE, DWORD) { return TRUE; }

    typedef BOOL (*MONITORENUMPROC)(HMONITOR, HDC, RECT*, LPARAM);
    inline BOOL EnumDisplayMonitors(HDC, RECT*, MONITORENUMPROC lpfnEnum, LPARAM dwData) {
        if (lpfnEnum) {
            RECT rc = {0, 0, 1920, 1080};
            lpfnEnum((HMONITOR)0x10, nullptr, &rc, dwData);
            RECT rc2 = {1920, 0, 3840, 1080};
            lpfnEnum((HMONITOR)0x11, nullptr, &rc2, dwData);
        }
        return TRUE;
    }

    inline BOOL GetMonitorInfoA(HMONITOR /*hMon*/, MONITORINFO* lpmi) {
        if (lpmi) {
            lpmi->rcMonitor = {0, 0, 1920, 1080};
            lpmi->rcWork = {0, 0, 1920, 1040};
        }
        return TRUE;
    }
#endif

#endif // GAMEOVERLAY_PLATFORM_HEADERS_H
