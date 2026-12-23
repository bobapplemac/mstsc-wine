# ADR-0061 — Accept taskbar fullscreen hints (patch 0050)

2026-12-22. See EXP-082 and R-040.

MSTSC calls ITaskbarList2::MarkFullscreenWindow while positioning a new
RemoteApp window. E_NOTIMPL aborts creation before the window is shown.
Server 2022 accepts both values even for a hidden top-level window.

Return S_OK for the advisory notification. Wine leaves stacking to the
window manager. This change does not implement Windows taskbar auto-hide
or fullscreen policy. It neither shows windows directly nor special-cases
MSTSC. The taskbar-fullscreen fixture checks clearing, setting and clearing
the hint on a hidden window. Invalid handles and virtual-desktop taskbar
behavior remain untested.
