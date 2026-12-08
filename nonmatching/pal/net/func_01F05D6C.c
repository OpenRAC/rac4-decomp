/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. SIZE ours 456 / disc 452.
 *
 * The parser loop and its register save and restore order differ.
 * The list collector bounds and initializes the 100-node output array. The list slots and arena must accept that returned count. D_0016E3A8 uses the PAL data binding.
 * 24/24 checked references match at their offsets. 0/0 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01F05D6C nonmatching/pal/net/func_01F05D6C.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"

typedef struct {
    char *title;
    char *label;
    s32 f8;
    char *description;
    char *type;
    s32 f14;
    u32 id;
} ParsedMenuItem;

typedef struct {
    u8 pad00[8];
    s32 arena;
} NetworkAllocator;

typedef struct {
    s32 root;
    u8 pad04[0x7C];
    NetworkAllocator *allocator;
    u8 pad84[0x3C];
    ParsedMenuItem *items[100];
    u8 pad250[8];
    s32 count;
} ParsedMenu;

extern char D_0019E280[];
extern char D_0019E2E0[];
extern u8 D_0019E2E8[];
extern u8 D_0019E2B0[];
extern char D_0019E2F0[];
extern u8 D_0019E2F8[];
extern char D_0019E300[];
extern u32 D_0016E3A8[];
extern s32 func_01EE3960(void *);
extern s32 func_01EE3AAC(void *);
extern s32 func_01EE3AC0(void *);
extern s32 func_01EE3A18(void *, const u8 *);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);
extern s32 func_01EF3520(s32, char *, s32 *, s32);
extern u32 func_01F05D34(void *, u32 *);
extern void func_01F06988(char *);
extern s32 func_01EF3318(s32, s32, s32 *);

/* Collect matching nodes and construct their menu item records. */
void func_01F05D6C(ParsedMenu *menu)
{
    s32 nodes[100];
    s32 i;
    s32 count;
    ParsedMenuItem **slot;
    s32 *nodeCursor;

    if (func_01EE3AC0((void *)menu->root) == 0)
        func_01F0C090(D_0019E280, 0x208);
    i = 0;
    func_01EE3960((void *)menu->root);
    count = func_01EF3520(menu->root, D_0019E2E0, nodes, 100);

    if (count > 0) {
        slot = menu->items;
        nodeCursor = nodes;
        do {
            s32 node = *nodeCursor++;
            ParsedMenuItem *item;
            char *description;
            char *type;
            u32 id;
            char *label;

            *slot = (ParsedMenuItem *)func_01EF04A4(menu->allocator->arena, sizeof(*item), 0, 0x214, (s32)D_0019E280);
            func_01F05D34(menu, (u32 *)*slot);
            (*slot)->title = (char *)func_01EE3AAC((void *)func_01EE3960((void *)node));
            (*slot)->label = (char *)func_01EE3A18((void *)node, D_0019E2E8);
            description = (char *)func_01EE3A18((void *)node, D_0019E2B0);
            item = *slot;
            item->description = description;
            if (description == NULL)
                item->description = D_0019E2F0;
            type = (char *)func_01EE3A18((void *)node, D_0019E2F8);
            (*slot)->type = type;
            if (type == NULL)
                func_01F0C090(D_0019E280, 0x227);
            item = *slot;
            id = D_0016E3A8[0]++;
            label = item->label;
            item->id = id;
            if (label != NULL) {
                func_01F06988(label);
                func_01EF3318(node, (s32)D_0019E300, &(*slot)->f8);
            }
            ++i;
            ++slot;
        } while (i < count);
    }
    menu->count = count;
}
