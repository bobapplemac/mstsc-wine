# ADR-0060 — Report the uncloaked state for Wine windows (patch 0049)

2026-12-22. See EXP-081 and R-039.

MSTSC queries DWMWA_CLOAKED as each RAIL window is created. Wine returned
E_NOTIMPL. Native Server 2022 returned S_OK with a zero DWORD for both hidden
and shown layered windows. A two-byte buffer produced E_INVALIDARG and
an eight-byte buffer succeeded.

Wine does not implement DWM cloaking. Report zero for this query while
preserving the existing composition and HWND checks. Reject null and short
output buffers. A hidden window should not be reported as cloaked. No setter,
implicit show or application check is added. The tests/static/dwm-cloaked
fixture checks the two states and guards against overwriting adjacent bytes.
