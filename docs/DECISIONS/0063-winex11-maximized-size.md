# ADR-0063 — Avoid repeated maximized geometry corrections (patch 0051)

2026-12-22. See R-043 and EXP-089 through EXP-091.

MSTSC limits its client area to the remote desktop resolution. A maximized
managed X11 window can be larger. The X11 driver already leaves the size
of that window to the window manager. Each new state notification can
nevertheless tell Win32 to adopt the same larger rectangle. The client
then corrects its size again and Wine replaces its drawing surface.

Remember the source and target rectangles of the last maximized correction
per window. Suppress only a repeated pair. Allow changes of geometry and
reset the comparison on a window state command or leaving maximized state.
Keep foreground handling and ordinary windowed resizing intact. The change
does not inspect the application, alter the negotiated desktop resolution,
or request extra network updates.

The maximized-size fixture counts oversized WM_SIZE deliveries under
Metacity, then restores and maximizes again. Exit 2 identifies the baseline
loop. An unexpected setup failure is a test failure. This fixture requires
a window manager and is skipped when Metacity is unavailable.

An application that deliberately returns to the exact same rectangle
during one maximization may keep that size until the target changes.
Other window managers and mixed-DPI monitor transitions need coverage.
