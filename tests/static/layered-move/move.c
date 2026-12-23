/* A layered proxy adjusts its drag rectangle before forwarding clicks
 * relative to an independently positioned window. */
#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include <stdlib.h>

static int entered, moving, exited;

static LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    RECT r;
    switch (msg)
    {
    case WM_NCHITTEST:
        GetWindowRect(hwnd, &r);
        return GET_Y_LPARAM(lp) < r.top + 25 ? HTCAPTION : HTCLIENT;
    case WM_ENTERSIZEMOVE:
        entered++;
        break;
    case WM_MOVING:
        moving++;
        /* Simulate an application snapping to a known remote origin. */
        SetRect((RECT *)lp, 400, 240, 800, 540);
        return TRUE;
    case WM_EXITSIZEMOVE:
        exited++;
        break;
    case WM_LBUTTONDOWN:
        GetWindowRect(hwnd, &r);
        printf("enter=%d moving=%d exit=%d origin=%ld,%ld click=%d,%d\n",
               entered, moving, exited, r.left, r.top, GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        if (entered != 1 || exited != 1) exit(1);
        if (!moving && r.left == 500 && r.top == 300 && GET_X_LPARAM(lp) == 80 && GET_Y_LPARAM(lp) == 60)
            exit(2);
        exit(!(moving && r.left == 400 && r.top == 240 && GET_X_LPARAM(lp) == 180 && GET_Y_LPARAM(lp) == 120));
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int main(void)
{
    WNDCLASSW wc = {0};
    HWND hwnd;
    MSG msg;
    wc.lpfnWndProc = wndproc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = L"LayeredMoveTest";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 1;
    hwnd = CreateWindowExW(WS_EX_LAYERED, wc.lpszClassName, L"Layered move test",
                           WS_POPUP | WS_SYSMENU | WS_MINIMIZEBOX, 100, 100, 400, 300,
                           NULL, NULL, wc.hInstance, NULL);
    if (!hwnd || !SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA)) return 1;
    ShowWindow(hwnd, SW_SHOW);
    while (GetMessageW(&msg, NULL, 0, 0) > 0) DispatchMessageW(&msg);
    return 1;
}
