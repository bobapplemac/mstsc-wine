/* Hidden and cloaked are distinct states, including for RemoteApp windows. */
#include <windows.h>
#include <dwmapi.h>
#include <stdio.h>

static int query(HWND window, DWORD size, HRESULT expected)
{
    DWORD result[2] = {0xdeadbeef, 0xdeadbeef};
    HRESULT hr = DwmGetWindowAttribute(window, DWMWA_CLOAKED, result, size);

    printf("DWMWA_CLOAKED size=%lu hr=%08lx flags=%08lx\n", size, hr, result[0]);
    if (hr == E_NOTIMPL) return 2;
    return hr != expected || result[0] != (expected == S_OK ? 0 : 0xdeadbeef) ||
           result[1] != 0xdeadbeef;
}

int main(void)
{
    HWND w = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW, L"STATIC", NULL,
                             WS_POPUP, 40, 40, 64, 64, NULL, NULL, NULL, NULL);
    int result;

    if (!w) return 1;
    result = query(w, sizeof(DWORD), S_OK);
    if (!result)
    {
        result = query(w, 2, E_INVALIDARG) || query(w, 8, S_OK) ||
                 !SetLayeredWindowAttributes(w, 0, 255, LWA_ALPHA);
        ShowWindow(w, SW_SHOWNOACTIVATE);
        result = result || !IsWindowVisible(w) || query(w, sizeof(DWORD), S_OK);
    }
    DestroyWindow(w);
    return result;
}
