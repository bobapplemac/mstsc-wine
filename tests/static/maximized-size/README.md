# Maximized RDP desktop repaint regression

The automated test exercises Wine's X11 window sizing without needing
credentials or Microsoft files. Metacity must be available. Run it from a
nested display with the tools used by the regression suite.

```bash
tests/lib/xephyr.sh start :5
export DISPLAY=:5
out="$PWD/artifacts/maximized-size"
tests/static/maximized-size/build.sh "$out"
tests/static/maximized-size/run.sh "$PWD/build/install-wine-11.0/bin/wine" "$out"
```

The runner uses its own 1024×768 Xephyr on :11. Use the runner's third
argument for a different unused display. The fixture corrects an oversized
maximized client to 800×540. It checks that the resize count settles and
that a second maximization after restore still delivers a size change.
Exit 2 identifies repeated resizing on baseline Wine. Exit 0 indicates a pass.
Other exits indicate test errors or an unexpected result.

## Live check with a private Windows endpoint

1. Use Metacity in a 1280×800 Xephyr. Open a windowed 1024×700 desktop
   with genuine MSTSC and maximize the connection window. The X client
   area should exceed the remote resolution. Leave smart sizing off.
2. In an empty remote Notepad document, type
   `Windows Server 2022 desktop RDP test` at about 55 ms per character.
   Wait at least 600 ms without touching the window. Look for stale
   vertical carets or gaps. Compare with Ctrl+A followed by End.
3. Repeat with varied 35-character alphanumeric lines, then restore and
   maximize again. A single line can miss the issue. Repeat at 25 ms per
   character. Compare glyphs inside the text span, excluding the final
   caret. Use only disposable content and keep captures private.
4. If diagnosing geometry, count repeated identical corrections for the
   desktop HWND. Distinguish real size changes from repeated delivery of
   the same rectangle pair. Keep opt-in traces private. See EXP-089–091.
