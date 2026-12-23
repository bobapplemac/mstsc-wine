# ADR-0058 — Return an empty default high-contrast scheme (patch 0047)

Accepted 2026-12-22. See EXP-077, EXP-078 and R-036–037.

When a valid SPI_GETHIGHCONTRAST query succeeds, win32u now supplies a
zero-terminated empty wide string with static lifetime. Native Server 2022
returned such a string with high contrast off. Wine 11.0 returned NULL,
which the Microsoft RemoteApp client dereferenced while measuring the string.

Keep the existing flags and size validation. No change to ANSI conversion,
theme selection, high contrast support or the setter. The returned pointer
does not require caller allocation and remains valid after the call.
The PE test in tests/static/high-contrast checks the default prefix and
distinguishes the upstream NULL result from a failed API call.

The live retry reached a server-side Notepad process and a local RAIL window.
The window was hidden and did not paint when shown manually. That rendering
problem remains open.
