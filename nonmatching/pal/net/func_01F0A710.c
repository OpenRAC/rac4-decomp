/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. BYTES 21/352 (15 words differ).
 *
 * The final scan uses different cursor and count registers and likely branches. A lookup call and the PAL table load shift.
 * The expected AST node kinds and named-option table come from the existing PAL catalogue and data mapping.
 * 18/20 checked references match at their offsets. 2/2 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01F0A710 nonmatching/pal/net/func_01F0A710.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"

extern const char D_0019E690[];
extern const char D_0019E6A8[];
extern char D_0019E658[];
extern const char *D_0016E430__pal[];
extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE38EC(s32 *);
extern s32 func_01EE3960(void *);
extern s32 func_01EE3A98(void *);
extern s32 func_01EE3AAC(void *);

/* Read the named option and return its index in the option table. */
s32 func_01F0A710(void *unused, void *node)
{
    s32 result = 1;
    const char **option;
    const char *label;
    s32 i;

    if (node == NULL || func_0011A8A0(D_0019E690, (const char *)func_01EE3A98(node)) != 0)
        func_01F0C090(D_0019E658, 0xD3);

    node = (void *)func_01EE3960(node);
    while (node != NULL &&
           (func_01EE3A98(node) == 0 ||
            func_0011A8A0(D_0019E6A8, (const char *)func_01EE3A98(node)) != 0)) {
        node = (void *)func_01EE38EC(node);
    }
    if (node == NULL || func_0011A8A0(D_0019E6A8, (const char *)func_01EE3A98(node)) != 0)
        func_01F0C090(D_0019E658, 0xDF);

    if (node != NULL) {
        option = D_0016E430__pal;
        i = 0;
        label = (const char *)func_01EE3AAC((void *)func_01EE3960(node));
        for (; i < 23; ++i, ++option) {
            if (label != NULL && func_0011A8A0(label, *option) == 0) {
                result = i;
                break;
            }
        }
    }
    return result;
}
