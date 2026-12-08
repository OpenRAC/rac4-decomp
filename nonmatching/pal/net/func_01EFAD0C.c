/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: BYTES 75/584 (47 words differ).
 *
 * Uses the shared text context and line types and reduces the number of differing words from 51 to 47. The remaining predecessor and extents requirements are documented below.
 *
 * Stopped at 8 wrapper attempts. Best candidate is p7.c with BYTES 75/584 (47 words differ), improving on the 51-word retained draft. It uses shared NetTextContext and NetTextLine, the canonical filename D_0019D240 and the inverted final branch order. The existing main and frontbin data rows bind the filename to PAL 0019D2C0. Both physical bodies independently compare equal over 584 bytes. p6 tied the old verdict at 86/584. Guarded and explicitly wrapping variants p1 through p5 changed size. p8 failed the C89 compiler because it declared adjacent pointers after a statement.
 *
 * The previous-line case requires a valid row and cursor. The initializers 01EF9D10 and 01EFB38C set the first line start to zero, and 01EFA964 writes the start of the next row after the current row. This supports the positive cursor/start branch requiring a predecessor. The lower neighbor and right edge logic still rely on the caller's consistent allocated row interval, and the forward text helper requires a nonnegative cursor into terminated text. The tracked direct PAL caller 01EFAA2C clamps the cursor above the text capacity and indexes the row before invoking the candidate. A complete upstream proof of row-capacity and cursor lower-bound invariants is still needed for an exact promotion.
 *
 * Remaining differences are the signed halfword load grouping, shared temporary registers, and scheduling in the upper and lower caret cases.
 *
 * Reproduce from the clone root with python tools/check_func.py --version pal func_01EFAD0C p7.c --diff.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EFAD0C nonmatching/pal/net/func_01EFAD0C.c --diff
 */
#include "pal/net_text_layout.h"
#include "network_diagnostic.h"

extern char D_0019D240[];
extern s32 func_01EFCDF0(s8 *, s32);
extern s32 func_01EFCE48(char *, s32);

/* Compute the cursor positions of the four adjacent text selections. */
void func_01EFAD0C(NetTextContext *selection)
{
    s32 row = selection->fF4;
    s32 cursor = selection->fD4;
    NetTextLine *range;

    if (row > 0) {
        s32 column;
        s32 start;
        s32 end;
        s32 pos;

        range = &selection->f118[row];
        start = range[-1].f0;
        end = range[-1].f2;
        column = cursor - range->f0;
        pos = start + column;
        if (end - start < column) {
            selection->fDC = end;
            if (end < 0)
                selection->fDC = 0;
        } else {
            selection->fDC = pos;
            if (pos < 0)
                selection->fDC = 0;
        }
    } else {
        selection->fDC = cursor;
        if (cursor < 0)
            func_01F0C090(D_0019D240, 0x5AF);
    }

    row = selection->fF4;
    cursor = selection->fD4;
    if (row < selection->fEC - 1 && selection->fFC >= 2) {
        s32 column;
        s32 start;
        s32 end;
        s32 pos;

        range = &selection->f118[row];
        start = range[1].f0;
        end = range[1].f2;
        column = cursor - range->f0;
        pos = start + column;
        if (end - start < column) {
            selection->fE0 = end;
            if (end < 0) {
                selection->fE0 = cursor;
                if (cursor < 0)
                    func_01F0C090(D_0019D240, 0x5C1);
            }
        } else {
            selection->fE0 = pos;
            if (pos < 0) {
                selection->fE0 = cursor;
                if (cursor < 0)
                    func_01F0C090(D_0019D240, 0x5CB);
            }
        }
    } else {
        selection->fE0 = cursor;
        if (cursor < 0)
            func_01F0C090(D_0019D240, 0x5D1);
    }

    cursor = selection->fD4;
    range = &selection->f118[selection->fF4];
    if (cursor == range->f0) {
        if (cursor > 0) {
            s32 end = range[-1].f2;
            selection->fE4 = end;
            if (end < 0)
                func_01F0C090(D_0019D240, 0x5DA);
        } else {
            selection->fE4 = cursor;
            if (cursor < 0)
                func_01F0C090(D_0019D240, 0x5DF);
        }
    } else {
        s32 left = func_01EFCDF0((s8 *)selection->fB4, cursor);
        selection->fE4 = left;
        if (left < 0)
            func_01F0C090(D_0019D240, 0x5E5);
    }

    row = selection->fF4;
    cursor = selection->fD4;
    range = &selection->f118[row];
    if (cursor == range->f2) {
        if (row + 1 < selection->fFC + selection->fF0) {
            selection->fE8 = range[1].f0;
        } else {
            selection->fE8 = cursor;
            return;
        }
    } else {
        selection->fE8 = func_01EFCE48((char *)selection->fB4, cursor);
    }
}
