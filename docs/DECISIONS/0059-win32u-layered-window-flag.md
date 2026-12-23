# ADR-0059 — Accept bit 0x20 in layered-window updates (patch 0048)

Accepted 2026-12-22. See EXP-080 and R-038.

MSTSC initializes each hidden RAIL window using UpdateLayeredWindow with
ULW_ALPHA | 0x20. Wine rejected these updates before copying any pixels.
The same test executable on Server 2022 accepted 0x20 by itself, 0x22 and
0x24. It rejected 0x12, 0x42 and 0x80000002 with ERROR_INVALID_PARAMETER.

Allow that single bit in the win32u validation mask. Leave all other checks
and rendering paths intact. No implicit show is needed. Windows left the
window hidden after a successful update. The complete semantics of this
undocumented bit remain unknown.

The tests/static/layered-window fixture checks an ordinary alpha update, an
unrecognized bit and the RemoteApp combination on separate hidden windows.
In the live test this change made the window paint when manually shown.
