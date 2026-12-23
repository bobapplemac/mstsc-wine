# ADR-0062 — Register the RemoteApp session manager during prefix setup

2026-12-22. Supersedes the opt-in requirement of ADR-0057. See EXP-087
and R-042.

A trusted RemoteApp file should open directly through the same launcher
as a desktop file. Register the five values from ADR-0057 under the prefix
setup lock after installing mstsc.exe. The launcher does not parse RDP
settings or accept connection prompts on the user's behalf.

Use state format 3 to invalidate an existing format-2 marker even when
the Wine runtime, components and DPI are unchanged. Write the new marker
only after registration succeeds. Development prefixes without the client
can still initialize before import. Keep --enable-remoteapp for repairs
and compatibility with existing scripts.

The lab covers one client build and one server. Other client versions may
need different COM identifiers. Changing the launcher default leaves the
Phase 1 acceptance scope unchanged.
