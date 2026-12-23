#define COBJMACROS
#include <windows.h>
#include <shobjidl.h>
#include <stdio.h>

int main(void)
{
    ITaskbarList2 *list;
    HWND hwnd;
    HRESULT clear, mark, reset;
    if (FAILED(CoInitialize(NULL))) return 1;
    hwnd = CreateWindowW(L"STATIC", L"Taskbar hint", WS_POPUP | WS_CAPTION,
                         10, 10, 300, 200, NULL, NULL, NULL, NULL);
    if (!hwnd || FAILED(CoCreateInstance(&CLSID_TaskbarList, NULL, CLSCTX_INPROC_SERVER,
                                         &IID_ITaskbarList2, (void **)&list))) return 1;
    if (FAILED(ITaskbarList2_HrInit(list))) return 1;
    clear = ITaskbarList2_MarkFullscreenWindow(list, hwnd, FALSE);
    mark = ITaskbarList2_MarkFullscreenWindow(list, hwnd, TRUE);
    reset = ITaskbarList2_MarkFullscreenWindow(list, hwnd, FALSE);
    printf("clear=%08lx mark=%08lx reset=%08lx\n", clear, mark, reset);
    ITaskbarList2_Release(list);
    DestroyWindow(hwnd);
    CoUninitialize();
    if (clear == E_NOTIMPL && mark == E_NOTIMPL && reset == E_NOTIMPL) return 2;
    return clear != S_OK || mark != S_OK || reset != S_OK;
}
