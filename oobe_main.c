#define UNICODE
#define _UNICODE

#include <windows.h>

#define BTN_COUNT 3

static const wchar_t g_className[] = L"DimaOSOOBEWindowClass";

static RECT g_buttons[BTN_COUNT];

static const wchar_t* g_buttonText[BTN_COUNT] = {
    L"Установить компоненты ядра",
    L"Оптимизировать систему",
    L"Завершить установку и удалить профиль DimaOS"
};

static BOOL RunCommandHidden(const wchar_t* commandLine)
{
    STARTUPINFOW si = { 0 };
    PROCESS_INFORMATION pi = { 0 };
    wchar_t cmdBuffer[512];

    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    lstrcpynW(cmdBuffer, commandLine, (int)(sizeof(cmdBuffer) / sizeof(cmdBuffer[0])));

    if (!CreateProcessW(NULL, cmdBuffer, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
    {
        return FALSE;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return TRUE;
}

static void DrawDSEmblem(HDC hdc, int x, int y)
{
    HPEN pen = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    Arc(hdc, x + 2, y + 2, x + 54, y + 54, x + 18, y + 2, x + 18, y + 54);
    MoveToEx(hdc, x + 18, y + 6, NULL);
    LineTo(hdc, x + 18, y + 50);

    Arc(hdc, x + 48, y + 6, x + 90, y + 28, x + 84, y + 8, x + 52, y + 16);
    Arc(hdc, x + 48, y + 24, x + 90, y + 48, x + 52, y + 38, x + 84, y + 46);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

static void DrawCornerShapes(HDC hdc, int width, int height)
{
    HPEN pen = CreatePen(PS_SOLID, 3, RGB(255, 255, 255));
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    /* Top-right */
    Rectangle(hdc, width - 150, 26, width - 110, 66);
    Ellipse(hdc, width - 100, 26, width - 60, 66);
    POINT triTopRight[] = {
        { width - 46, 66 },
        { width - 26, 26 },
        { width - 6, 66 },
        { width - 46, 66 }
    };
    Polyline(hdc, triTopRight, 4);

    MoveToEx(hdc, width - 146, 84, NULL);
    LineTo(hdc, width - 110, 120);
    MoveToEx(hdc, width - 110, 84, NULL);
    LineTo(hdc, width - 146, 120);

    /* Bottom-left */
    Rectangle(hdc, 22, height - 122, 62, height - 82);
    Ellipse(hdc, 72, height - 122, 112, height - 82);
    POINT triBottomLeft[] = {
        { 124, height - 82 },
        { 144, height - 122 },
        { 164, height - 82 },
        { 124, height - 82 }
    };
    Polyline(hdc, triBottomLeft, 4);

    MoveToEx(hdc, 176, height - 120, NULL);
    LineTo(hdc, 212, height - 84);
    MoveToEx(hdc, 212, height - 120, NULL);
    LineTo(hdc, 176, height - 84);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

static void DrawButton(HDC hdc, const RECT* rc, const wchar_t* text)
{
    Rectangle(hdc, rc->left, rc->top, rc->right, rc->bottom);

    RECT textRc = *rc;
    DrawTextW(hdc, text, -1, &textRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

static void PaintWindow(HWND hwnd, HDC hdc)
{
    RECT rc;
    GetClientRect(hwnd, &rc);

    HBRUSH bg = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &rc, bg);
    DeleteObject(bg);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    LOGFONTW lfTitle = { 0 };
    lfTitle.lfHeight = -62;
    lfTitle.lfWeight = FW_BOLD;
    lfTitle.lfCharSet = RUSSIAN_CHARSET;
    lstrcpyW(lfTitle.lfFaceName, L"Segoe UI");

    LOGFONTW lfButton = { 0 };
    lfButton.lfHeight = -30;
    lfButton.lfWeight = FW_BOLD;
    lfButton.lfCharSet = RUSSIAN_CHARSET;
    lstrcpyW(lfButton.lfFaceName, L"Segoe UI");

    HFONT hTitle = CreateFontIndirectW(&lfTitle);
    HFONT hBtn = CreateFontIndirectW(&lfButton);
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitle);

    DrawDSEmblem(hdc, 24, 20);
    DrawTextW(hdc, L"DimaOS 10 OOBE", -1, &rc, DT_TOP | DT_CENTER | DT_SINGLELINE);
    DrawCornerShapes(hdc, rc.right - rc.left, rc.bottom - rc.top);

    SelectObject(hdc, hBtn);

    g_buttons[0].left = 130; g_buttons[0].top = 150; g_buttons[0].right = rc.right - 130; g_buttons[0].bottom = 210;
    g_buttons[1].left = 130; g_buttons[1].top = 230; g_buttons[1].right = rc.right - 130; g_buttons[1].bottom = 290;
    g_buttons[2].left = 80;  g_buttons[2].top = 310; g_buttons[2].right = rc.right - 80;  g_buttons[2].bottom = 380;

    DrawButton(hdc, &g_buttons[0], g_buttonText[0]);
    DrawButton(hdc, &g_buttons[1], g_buttonText[1]);
    DrawButton(hdc, &g_buttons[2], g_buttonText[2]);

    SelectObject(hdc, oldFont);
    DeleteObject(hTitle);
    DeleteObject(hBtn);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        PaintWindow(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_LBUTTONDOWN:
    {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        POINT pt = { x, y };

        if (PtInRect(&g_buttons[0], pt))
        {
            RunCommandHidden(L"cmd.exe /c core.bat");
        }
        else if (PtInRect(&g_buttons[1], pt))
        {
            RunCommandHidden(L"cmd.exe /c opt.bat");
        }
        else if (PtInRect(&g_buttons[2], pt))
        {
            RunCommandHidden(L"cmd.exe /c net user DimaOS /delete");
            PostQuitMessage(0);
        }
        return 0;
    }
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
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = g_className;

    if (!RegisterClassW(&wc))
    {
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        0,
        g_className,
        L"DimaOS 10 OOBE",
        WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX),
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1100,
        560,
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
