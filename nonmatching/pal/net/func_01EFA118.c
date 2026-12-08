/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. BYTES 212/396 (70 words differ).
 *
 * The shared diagnostic block still changes the order of the refresh and diagnostic calls.
 * Arithmetic assumes valid viewport indices and a repeat counter maintained by this input path.
 * 0/6 checked references match at their offsets. 6/6 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EFA118 nonmatching/pal/net/func_01EFA118.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"

typedef struct {
    u8 pad00[0x80];
    s32 *display;
    u8 pad84[0x44];
    s32 repeats;
    u8 padCC[8];
    s32 cursor;
    u8 padD8[4];
    s32 above;
    s32 below;
    u8 padE4[8];
    s32 rows;
    s32 top;
    s32 selected;
    u8 padF8[4];
    s32 visible;
} TextViewport;

extern char D_0019D2C0[];
extern void func_01EFAA2C(TextViewport *, s32);

/* Move the viewport selection in response to vertical input. */
void func_01EFA118(TextViewport *viewport, s8 direction, s32 keepCursor)
{
    s32 selected;
    s32 top;
    s32 cursor;
    s32 diagnostic;

    if (viewport->repeats++ < 3 && direction >= -0x78 && direction < 0x79)
        return;

    viewport->repeats = 0;
    if (direction < 0) {
        selected = viewport->selected;
        top = viewport->top;

        if (top < selected) {
            viewport->selected = selected - 1;
            if (keepCursor == 0) {
                cursor = viewport->above;
                viewport->cursor = cursor;
                if (cursor < 0) {
                    diagnostic = 0x2A3;
                    goto report;
                }
            }
            goto refresh;
        }
        if (top > 0) {
            viewport->top = top - 1;
            viewport->selected = selected - 1;
            if (keepCursor == 0) {
                cursor = viewport->above;
                viewport->cursor = cursor;
                if (cursor < 0) {
                    diagnostic = 0x2B0;
                    goto report;
                }
            }
            goto refresh;
        }
    } else if (direction > 0) {
        top = viewport->top;
        selected = viewport->selected;

        if (selected < top + viewport->visible - 1) {
            viewport->selected = selected + 1;
            if (keepCursor == 0) {
                cursor = viewport->below;
                viewport->cursor = cursor;
                if (cursor < 0) {
                    diagnostic = 0x2BF;
                    goto report;
                }
            }
            goto refresh;
        }
        if (selected < viewport->rows - 1) {
            viewport->top = top + 1;
            viewport->selected = selected + 1;
            if (keepCursor == 0) {
                cursor = viewport->below;
                viewport->cursor = cursor;
                if (cursor < 0)
                    func_01F0C090(D_0019D2C0, 0x2CC);
            }
            func_01EFAA2C(viewport, *viewport->display);
        }
    }
    return;

report:
    func_01F0C090(D_0019D2C0, diagnostic);
refresh:
    func_01EFAA2C(viewport, *viewport->display);
}
