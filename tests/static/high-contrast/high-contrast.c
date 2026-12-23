/* RemoteApp reads the scheme string even when high contrast is off. */
#include <windows.h>
#include <stdio.h>

int main(void)
{
    HIGHCONTRASTW hc = { sizeof(hc) };

    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0))
    {
        printf("SPI_GETHIGHCONTRAST failed: %lu\n", GetLastError());
        return 1;
    }
    if (!hc.lpszDefaultScheme)
    {
        puts("NULL scheme");
        return 2;
    }
    if (hc.lpszDefaultScheme[0])
    {
        puts("Unexpected nonempty scheme in the default test prefix");
        return 1;
    }
    puts("Empty scheme");
    return 0;
}
