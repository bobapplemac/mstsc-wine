# ADR-0057 — Opt-in RemoteApp session manager registration

Experimental, 2026-12-22. See EXP-076 and R-034. ADR-0062 supersedes the opt-in requirement.

Register the local server, automation proxy and embedded type library in the
selected Wine prefix with `mstsc --enable-remoteapp`. The launcher
uses the stable Windows path to the imported executable, so an AppImage mount
change does not invalidate the registration. Publish the class last. Rerunning
the command overwrites the same five values. Use a disposable prefix for rollback.

Class registration alone failed at interface marshalling. The existing executable
and Wine automation proxy completed the exchange without new binaries or a Wine
patch. Keep this separate from automatic initialization until live RemoteApp and
desktop regression tests pass. Recheck the GUIDs and type library version for
other client builds before enabling this by default.
