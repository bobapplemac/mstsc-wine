# ADR-0065 — Keep RemoteApp drag initiation inside the proxy (0053)

MSTSC can warp the cursor to the exclusive right boundary of a layered
RAIL_WINDOW and inject a press to start a drag. The desktop can receive
that press. The move loop then never starts, so 0052 alone is insufficient.

In NtUserSetCursorPos, while the calling thread owns the foreground
layered RAIL_WINDOW and the left button is down, move an exact right or
bottom boundary point one pixel inside. Require the other coordinate to
be within the closed rectangle. Preserve points beyond the edge, normal
pointer motion and cursor positioning without the button held.

This is a downstream compatibility quirk. Wine's normal exclusive
rectangle semantics are correct. Globally changing hit testing would
affect unrelated applications. A deliberate warp to the boundary under
these exact conditions will also move one pixel. The edge fixture checks
both axes, the unpressed case, the near corner and a point beyond the
edge. The live failure was seen on the right edge (R-045).

The client immediately restores the original pointer position. When the
destination is another window on the same thread, a motion event can
reach the move loop. Starting at the synthetic press would count that
warp as a second displacement. For a caption move on this same layered
proxy class, sample the current cursor when starting the loop. The edge
fixture moves the pointer from 150 to 400 before the command and then
to 420 during it. Only the last 20 pixels should move the window.
