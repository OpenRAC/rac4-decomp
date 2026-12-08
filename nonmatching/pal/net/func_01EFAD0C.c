/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. BYTES 86/584 (51 words differ).
 *
 * The signed halfword boundary cases, width helper ordering and final caret branch still differ.
 * The caller must supply a consistent row and cursor range, including the predecessor row where the caret crosses a start boundary.
 * 16/16 checked references match at their offsets. 0/0 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EFAD0C nonmatching/pal/net/func_01EFAD0C.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"

typedef struct {
    s16 start;
    s16 end;
    u8 pad04[8];
} TextRange;

typedef struct {
    u8 pad00[0xB4];
    char *text;
    u8 padB8[0x1C];
    s32 cursor;
    u8 padD8[4];
    s32 above;
    s32 below;
    s32 left;
    s32 right;
    s32 rowCount;
    s32 fF0;
    s32 row;
    u8 padF8[4];
    s32 fFC;
    u8 pad100[0x18];
    TextRange *ranges;
} TextSelection;

extern char D_0019D2C0[];
extern s32 func_01EFCDF0(s8 *, s32);
extern s32 func_01EFCE48(char *, s32);

/* Compute the cursor positions of the four adjacent text selections. */
void func_01EFAD0C(TextSelection *selection)
{
    s32 row = selection->row;
    s32 cursor = selection->cursor;
    TextRange *range;

    if (row > 0) {
        s32 column;
        s32 start;
        s32 end;
        s32 pos;

        range = &selection->ranges[row];
        start = range[-1].start;
        end = range[-1].end;
        column = cursor - range->start;
        pos = start + column;
        if (end - start < column) {
            selection->above = end;
            if (end < 0)
                selection->above = 0;
        } else {
            selection->above = pos;
            if (pos < 0)
                selection->above = 0;
        }
    } else {
        selection->above = cursor;
        if (cursor < 0)
            func_01F0C090(D_0019D2C0, 0x5AF);
    }

    row = selection->row;
    cursor = selection->cursor;
    if (row < selection->rowCount - 1 && selection->fFC >= 2) {
        s32 column;
        s32 start;
        s32 end;
        s32 pos;

        range = &selection->ranges[row];
        start = range[1].start;
        end = range[1].end;
        column = cursor - range->start;
        pos = start + column;
        if (end - start < column) {
            selection->below = end;
            if (end < 0) {
                selection->below = cursor;
                if (cursor < 0)
                    func_01F0C090(D_0019D2C0, 0x5C1);
            }
        } else {
            selection->below = pos;
            if (pos < 0) {
                selection->below = cursor;
                if (cursor < 0)
                    func_01F0C090(D_0019D2C0, 0x5CB);
            }
        }
    } else {
        selection->below = cursor;
        if (cursor < 0)
            func_01F0C090(D_0019D2C0, 0x5D1);
    }

    cursor = selection->cursor;
    range = &selection->ranges[selection->row];
    if (cursor == range->start) {
        if (cursor > 0) {
            s32 end = range[-1].end;
            selection->left = end;
            if (end < 0)
                func_01F0C090(D_0019D2C0, 0x5DA);
        } else {
            selection->left = cursor;
            if (cursor < 0)
                func_01F0C090(D_0019D2C0, 0x5DF);
        }
    } else {
        s32 left = func_01EFCDF0((s8 *)selection->text, cursor);
        selection->left = left;
        if (left < 0)
            func_01F0C090(D_0019D2C0, 0x5E5);
    }

    row = selection->row;
    cursor = selection->cursor;
    range = &selection->ranges[row];
    if (cursor == range->end) {
        if (row + 1 >= selection->fF0 + selection->fFC) {
            selection->right = cursor;
            return;
        }
        selection->right = range[1].start;
    } else {
        selection->right = func_01EFCE48(selection->text, cursor);
    }
}
