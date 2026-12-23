# ADR-0064 — Deliver WM_MOVING during layered caption drags (0052)

Metacity handles Wine's delegated _NET_WM_MOVERESIZE without providing
the application a mutable WM_MOVING rectangle. The layered-move test
reproduces the missing callback on Wine 11.0 (EXP-097). A proxy can then
disagree with the remote window about where a click lands (R-045).

Use Wine's existing win32u move loop for SC_MOVE with HTCAPTION on
layered windows without caption or border bits. Leave sizing, keyboard
moves and standard frames on their existing paths. This gives applications
the standard Win32 opportunity to change the drag rectangle. These custom
windows may lose window-manager snapping during the move.

This is a candidate for upstream discussion with a native comparison and
broader WM testing. It addresses only drags that enter the move loop.
