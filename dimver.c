#define UNICODE
#define _UNICODE

#include <windows.h>

#define WINDOW_WIDTH 450
#define WINDOW_HEIGHT 300

static const wchar_t g_szClassName[] = L"DimaOSDimverWindowClass";

static void DrawLogo(HDC hdc, int x, int y)
{
    HPEN hPen = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    /* Outer curve of stylized D */
    Arc(hdc, x + 4, y + 4, x + 78, y + 78, x + 20, y + 4, x + 20, y + 78);

    /* Vertical spine of D */
    MoveToEx(hdc, x + 20, y + 8, NULL);
    LineTo(hdc, x + 20, y + 74);

    /* Inner accent bar (branding-inspired) */
    POINT accent[] = {
        { x + 26, y + 28 },
        { x + 58, y + 28 },
        { x + 58, y + 34 },
        { x + 30, y + 34 }
    };
    Polyline(hdc, accent, 4);

    /* Minimal S-like sweep next to D */
    Arc(hdc, x + 48, y + 16, x + 102, y + 52, x + 92, y + 18, x + 58, y + 36);
    Arc(hdc, x + 48, y + 34, x + 102, y + 70, x + 58, y + 52, x + 92, y + 68);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

static void DrawContent(HWND hwnd, HDC hdc)
{
    RECT rc;
    GetClientRect(hwnd, &rc);

    HBRUSH bg = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &rc, bg);
    DeleteObject(bg);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    DrawLogo(hdc, 22, 20);

    LOGFONTW lfTitle = { 0 };
    lfTitle.lfHeight = -54;
    lfTitle.lfWeight = FW_BOLD;
    lfTitle.lfCharSet = RUSSIAN_CHARSET;
    lstrcpyW(lfTitle.lfFaceName, L"Segoe UI");

    LOGFONTW lfText = { 0 };
    lfText.lfHeight = -28;
    lfText.lfWeight = FW_BOLD;
    lfText.lfCharSet = RUSSIAN_CHARSET;
    lstrcpyW(lfText.lfFaceName, L"Segoe UI");

    HFONT hTitleFont = CreateFontIndirectW(&lfTitle);
    HFONT hTextFont = CreateFontIndirectW(&lfText);
    HFONT hOldFont = (HFONT)SelectObject(hdc, hTitleFont);

    TextOutW(hdc, 118, 35, L"DimaOS 10 Pro", 12);

    SelectObject(hdc, hTextFont);
    TextOutW(hdc, 42, 130, L"Version: 22D1 Beta", 18);
    TextOutW(hdc, 42, 170, L"Build: 19044.Custom", 19);
    TextOutW(hdc, 42, 210, L"Developer: Dima", 15);

    SelectObject(hdc, hOldFont);
    DeleteObject(hTitleFont);
    DeleteObject(hTextFont);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        DrawContent(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    (void)hPrevInstance;
    (void)pCmdLine;

    WNDCLASSW wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = g_szClassName;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);

    if (!RegisterClassW(&wc))
    {
        return 1;
    }

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int x = (screenW - WINDOW_WIDTH) / 2;
    int y = (screenH - WINDOW_HEIGHT) / 2;

    HWND hwnd = CreateWindowExW(
        0,
        g_szClassName,
        L"DimaOS Version",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        x,
        y,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL);

    if (!hwnd)
    {
        return 1;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int)msg.wParam;
}
