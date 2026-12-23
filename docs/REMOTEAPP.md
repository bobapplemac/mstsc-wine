# RemoteApp experiment for [issue #3](https://github.com/bobapplemac/mstsc-wine/issues/3)

**Experimental.** Start with a build containing Wine patches 0047–0053.
Open the trusted `.rdp` file directly. The launcher registers the session manager automatically. The patches fix
a high-contrast crash, allow the client's initial layered-window updates,
answer its desktop window cloaking query and accept taskbar fullscreen hints.
No server-side binaries are needed in the prefix. RemoteApp remains outside Phase 1 acceptance (master spec §1.4).

In the Server 2022 lab, Notepad and Character Map ran together in one RDP
session under Xephyr with Metacity. Closing Notepad left Character Map
responsive. Reopening Notepad reused the connection (EXP-086). The test file included the issue's
`prompt for credentials on client:i:1`. Keep the original settings for a
real deployment. Testing did not cover brokers, multiple monitors,
taskbar policy or other applications.

## Try a patched package

From the checkout, point `client` at the packaged launcher (or the installed
mstsc-wine AppImage). Use a new prefix so the changes stay separate from desktop
sessions. Keep these variables set in the same shell for the whole test.

```bash
tests/lib/xephyr.sh start :5
export DISPLAY=:5
client="$PWD/artifacts/mstsc-wine-x86_64.AppImage"
lab=$(mktemp -d)
export MSTSC_WINE_HOME="$lab/home" MSTSC_WINE_PREFIX="$lab/prefix" MSTSC_WINE_STATE="$lab/state"
app=/path/to/trusted-published-app.rdp
"$client" "$app"
```

Initialization and upgrades write five persistent registry values in the
private prefix (ADR-0057). Close existing clients before an upgrade.
The optional `--enable-remoteapp` command repairs missing registration. Exit the test shell to
resume using the normal prefix. Remove
the temporary lab directory after all test processes exit. Treat its contents as
private. Never commit connection files, logs or credentials.

If the host cannot mount AppImages, set `export APPIMAGE_EXTRACT_AND_RUN=1`
before launch. This extracts the package on each invocation.

## Concurrent applications

Start one published app and leave it open. In the same shell with the same
prefix, run the second file after the first app has its own usable window.

```bash
"$client" /path/to/first.rdp &
# Wait for the first window and verify the connection.
"$client" /path/to/second.rdp &
```

Use the same server and account for both files. Verify both applications
respond, close one, then exercise the other and relaunch the first. Check
the server session IDs to distinguish session sharing from two logins.

### Post-drag clicks

With Notepad under Character Map, drag the Character Map title bar far
enough that the pointer leaves the original window in a single motion.
Double-click Q, then drag back over Notepad and double-click R. Repeat
and verify the sequence in Characters to copy. Click the minimize button
after a drag and restore the window. A window-manager shortcut alone
cannot verify the button hit. EXP-099 used a 1280×800 Xephyr display
and Metacity. The title bar moved from (150,80) to (919,148) and back.

The two fixtures in `tests/static/layered-move` check the move callback,
edge targeting and drag origin offline. They require Metacity, Xephyr and
xdotool. See ADR-0064 and ADR-0065 for the scope of the fixes.

## Offline check

Run `DISPLAY=:5 tests/remoteapp/test-session-manager.sh` with Xephyr running.
Pass the new AppImage as the first argument and optionally a format-2
package as the second to test migration. The test opens a minimal loopback
file in a disposable prefix and checks for two RPC replies on the session manager interface using
opt-in Wine OLE tracing. It closes the client without approving a connection.
This check depends on Wine 11's trace format. It does not check the RPC result
codes, networking, authentication or application rendering.

The regression suite exercises the four initial Wine changes with small Windows
programs in tests/static/high-contrast, tests/static/layered-window,
tests/static/dwm-cloaked and tests/static/taskbar-fullscreen. To distinguish the individual defects, compare
the following results in a default prefix.

| Query | Wine 11.0 | Expected with fixes |
|---|---|---|
| SPI_GETHIGHCONTRAST | NULL scheme | Empty wide string |
| UpdateLayeredWindow with 0x22 | Error 87 | Success, no implicit show |
| DWMWA_CLOAKED on a hidden layered window | E_NOTIMPL | S_OK and zero flags |
| MarkFullscreenWindow (clear, set, clear) | E_NOTIMPL | S_OK for all three |

## Live comparison

1. Use an authorized, isolated Windows test deployment with NLA enabled and a
   non-admin test account (see [endpoint notes](test-endpoint.md)). Use an existing
   published app or have the administrator [publish Notepad in an RDS collection](https://learn.microsoft.com/en-us/powershell/module/rdmgmt/new-rdremoteapp?view=windowsserver2022-ps).
   A desktop login alone does not establish that an alias is published.
2. Verify the supplied file with native Windows MSTSC first. Preserve the exact
   published alias, signature, broker and gateway settings. Test a desktop to the
   same deployment separately. Record client builds and the last successful stage.
3. Repeat under Wine as above. Check publisher, app and destination before
   connecting. Keep optional redirections off initially. Verify certificate identity,
   enter credentials interactively and confirm the server starts the requested app.
4. Require a usable standalone app window. Test typing, focus, menus, modal dialogs,
   moving, resizing, minimizing, restoring and closing. Launch a second app, close
   one while using the other, then reconnect and check for stranded processes.
   Repeat with the reporter's multi-monitor and permitted redirection settings
   individually. Retest the desktop and compare fresh and upgraded prefixes.
5. If blocked before consent, check for the class and interface errors in R-034.
   After consent, distinguish transport and NLA failures from Remote Programs
   (RAIL) negotiation, execution and window creation. Compare server session events
   with native Windows. Request only redacted stage names and error codes from the
   reporter. Keep any opt-in diagnostic traces private.
