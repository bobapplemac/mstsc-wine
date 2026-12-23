/* RemoteApp warps to the proxy's edge before synthesizing a second press. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static int check(HWND hwnd, int x, int y, BOOL inside)
{
    POINT p;
    if (!SetCursorPos(x, y) || !GetCursorPos(&p)) exit(1);
    printf("warp %d,%d -> %ld,%ld\n", x, y, p.x, p.y);
    if (inside && WindowFromPoint(p) != hwnd && p.x == x && p.y == y) return 1;
    if (p.x != x - (inside && x == 500) || p.y != y - (inside && y == 400) ||
        (inside && WindowFromPoint(p) != hwnd)) exit(1);
    return 0;
}

static LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_LBUTTONDOWN)
    {
        int misses;
        if (GetForegroundWindow() != hwnd || GetKeyState(VK_LBUTTON) >= 0) exit(1);
        check(hwnd, 501, 180, FALSE);
        check(hwnd, 100, 100, FALSE);
        misses = check(hwnd, 500, 180, TRUE);
        misses += check(hwnd, 150, 400, TRUE);
        /* The proxy restores the real pointer before starting SC_MOVE.
         * Only the subsequent 20-pixel physical motion belongs to the drag. */
        if (!SetCursorPos(400, 180)) exit(1);
        SendMessageW(hwnd, WM_SYSCOMMAND, SC_MOVE | HTCAPTION, MAKELPARAM(150, 180));
        SetTimer(hwnd, 1, 350, NULL);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, misses);
        return 0;
    }
    if (msg == WM_TIMER)
    {
        RECT r;
        int misses = GetWindowLongPtrW(hwnd, GWLP_USERDATA);
        GetWindowRect(hwnd, &r);
        printf("drag origin=%ld,%ld misses=%d\n", r.left, r.top, misses);
        if (misses == 2 && r.left == 370 && r.top == 100) exit(2);
        exit(misses || r.left != 120 || r.top != 100);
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
    wc.lpszClassName = L"RAIL_WINDOW";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 1;
    hwnd = CreateWindowExW(WS_EX_LAYERED, wc.lpszClassName, L"Layered edge test",
                           WS_POPUP | WS_SYSMENU, 100, 100, 400, 300, NULL, NULL, wc.hInstance, NULL);
    if (!hwnd || !SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA)) return 1;
    ShowWindow(hwnd, SW_SHOW);
    check(hwnd, 500, 180, FALSE);
    while (GetMessageW(&msg, NULL, 0, 0) > 0) DispatchMessageW(&msg);
    return 1;
}
