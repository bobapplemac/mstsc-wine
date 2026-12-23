/* RemoteApp first updates hidden layered windows with ULW_ALPHA | 0x20. */
#include <windows.h>
#include <stdio.h>

static int update(HDC dc, DWORD flags, BOOL expect_success)
{
    POINT origin = {0, 0};
    SIZE size = {64, 64};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    HWND window;
    BOOL ok, visible;
    DWORD error;

    window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW, L"STATIC", NULL,
                             WS_POPUP, 40, 40, 64, 64, NULL, NULL, NULL, NULL);
    if (!window) return 1;
    SetLastError(0);
    ok = UpdateLayeredWindow(window, NULL, NULL, &size, dc, &origin, 0, &blend, flags);
    error = GetLastError();
    visible = IsWindowVisible(window);
    DestroyWindow(window);
    printf("UpdateLayeredWindow flags=%#lx success=%d error=%lu visible=%d\n",
           flags, ok, ok ? 0 : error, visible);
    if (visible || (!ok && error != ERROR_INVALID_PARAMETER)) return 1;
    if (!!ok == expect_success) return 0;
    return flags == (ULW_ALPHA | 0x20) ? 2 : 1;
}

int main(void)
{
    BITMAPINFO info = { .bmiHeader = {sizeof(BITMAPINFOHEADER), 64, -64, 1, 32, BI_RGB} };
    HDC dc = CreateCompatibleDC(NULL);
    HBITMAP bitmap, old;
    void *bits;
    int result;

    if (!dc) return 1;
    bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!bitmap || !(old = SelectObject(dc, bitmap))) return 1;
    memset(bits, 0xff, 64 * 64 * 4);
    result = update(dc, ULW_ALPHA, TRUE) || update(dc, ULW_ALPHA | 0x40, FALSE);
    if (!result) result = update(dc, ULW_ALPHA | 0x20, TRUE);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    return result;
}
