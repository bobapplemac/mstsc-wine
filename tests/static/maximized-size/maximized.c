/* A remote desktop client limits the client area to the remote resolution.
 * Reapplying the WM's larger maximized rectangle must not create a size loop. */
#include <windows.h>
#include <stdio.h>

static unsigned oversized, corrections;
static const DWORD style = WS_OVERLAPPEDWINDOW;
static RECT limit = {0, 0, 800, 540};

static LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_SIZE && wp == SIZE_MAXIMIZED && LOWORD(lp) > 800)
    {
        oversized++;
        if (SetWindowPos(hwnd, NULL, 0, 0, limit.right - limit.left, limit.bottom - limit.top,
                         SWP_NOZORDER | SWP_NOACTIVATE))
            corrections++;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void pump(DWORD duration)
{
    DWORD start = GetTickCount();
    MSG msg;
    while (GetTickCount() - start < duration && oversized < 40)
    {
        if (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        else Sleep(1);
    }
}

int main(void)
{
    WNDCLASSW wc = {0};
    HWND hwnd;
    RECT rect;
    unsigned first, settled;
    wc.lpfnWndProc = wndproc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = L"MaximizedSizeTest";
    if (!RegisterClassW(&wc) || !AdjustWindowRect(&limit, style, FALSE)) return 1;
    hwnd = CreateWindowW(wc.lpszClassName, L"Maximized size test", style,
                         50, 50, 650, 420, NULL, NULL, wc.hInstance, NULL);
    if (!hwnd) return 1;
    ShowWindow(hwnd, SW_SHOW);
    pump(300);
    ShowWindow(hwnd, SW_MAXIMIZE);
    pump(800);
    settled = oversized;
    pump(1200);
    first = oversized;
    printf("oversized at settle=%u final=%u corrections=%u\n", settled, first, corrections);
    if (!first || corrections != first || !IsZoomed(hwnd)) return 1;
    if (first >= 10 && (first > settled || first >= 40)) return 2;
    if (first != settled || !GetClientRect(hwnd, &rect) || rect.right != 800) return 1;
    ShowWindow(hwnd, SW_RESTORE);
    pump(400);
    if (IsZoomed(hwnd)) return 1;
    ShowWindow(hwnd, SW_MAXIMIZE);
    pump(800);
    settled = oversized;
    pump(600);
    if (!IsZoomed(hwnd) || !GetClientRect(hwnd, &rect) || rect.right != 800 ||
        oversized <= first || oversized != settled || corrections != oversized) return 1;
    DestroyWindow(hwnd);
    return 0;
}
