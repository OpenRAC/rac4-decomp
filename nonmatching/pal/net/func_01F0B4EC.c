/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-strict-aliasing */
/*
 * PAL near match. BYTES 29/172 (11 words differ).
 *
 * The count and insertion pointer use different registers, and the final result load starts earlier. The recorded flags retain the post-store size reload.
 * 4/4 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01F0B4EC nonmatching/pal/net/func_01F0B4EC.c --diff
 */
#include "common.h"

typedef struct NetworkListBox NetworkListBox;
typedef struct {
    u8 pad00[0x80];
    s32 (*prepare)(NetworkListBox *, void *, s32);
} NetworkListBoxMethods;

struct NetworkListBox {
    u8 pad00[0xB0];
    const NetworkListBoxMethods *methods;
    u8 padB4[0x0C];
    void **items;
    s32 capacity;
    u8 padC8[4];
    s32 size;
};

extern char D_0019E718[];
extern void func_01F0C090(char *, s32);

/* Insert an item after checking the list capacity. */
s32 func_01F0B4EC(NetworkListBox *box, void *item)
{
    s32 size = box->size;
    s32 capacity = box->capacity;

    if (size >= capacity)
        return 0;
    if (item == NULL) {
        func_01F0C090(D_0019E718, 0x1A4);
        return 0;
    }
    if (box->methods->prepare(box, item, capacity) != -1)
        func_01F0C090(D_0019E718, 0x1AB);
    {
        void **items = box->items;
        size = box->size;
        items[size] = item;
        ++box->size;
    }
    return 1;
}
