/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"

typedef struct {
    char *title;
    char *href;
    s32 linkOption;
    char *itemClass;
    char *itemName;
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

extern char D_0019E280__pal[];
extern char D_0019E2E0[];
extern u8 D_0019E2E8[];
extern u8 D_0019E2B0__pal[];
extern char D_0019E2F0[];
extern u8 D_0019E2F8[];
extern char D_0019E300[];
extern u32 D_0016E3A8[];
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);
extern s32 xml_node_has_children(void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern s32 func_01EF3520(s32, char *, s32 *, s32);
extern u32 func_01F05D34(void *, u32 *);
extern void func_01F06988(s8 *);
extern s32 func_01EF3318(s32, s32, s32 *);

/* Build list box entries from ITEM nodes and resolve optional links. */
void func_01F05D6C__pal(ParsedMenu *menu)
{
    s32 nodes[100];
    s32 i;
    s32 count;
    ParsedMenuItem **slot;
    s32 *nodeCursor;

    if (xml_node_has_children((void *)menu->root) == 0)
        assert_fail(D_0019E280__pal, 0x208);
    xml_node_first_child((void *)menu->root);
    i = 0;
    count = func_01EF3520(menu->root, D_0019E2E0, nodes, 100);

    if (count > 0) {
        slot = menu->items;
        nodeCursor = nodes;
        do {
            s32 node = *nodeCursor;
            ParsedMenuItem *item;
            char *itemClass;
            char *itemName;
            u32 id;
            char *href;

            ++nodeCursor;
            *slot = (ParsedMenuItem *)func_01EF04A4(menu->allocator->arena, sizeof(*item), 0, 0x214, D_0019E280__pal);
            func_01F05D34(menu, (u32 *)*slot);
            (*slot)->title = (char *)xml_node_value((void *)xml_node_first_child((void *)node));
            (*slot)->href = (char *)xml_node_attribute((void *)node, D_0019E2E8);
            itemClass = (char *)xml_node_attribute((void *)node, D_0019E2B0__pal);
            (*slot)->itemClass = itemClass;
            if ((*slot)->itemClass == NULL)
                (*slot)->itemClass = D_0019E2F0;
            itemName = (char *)xml_node_attribute((void *)node, D_0019E2F8);
            (*slot)->itemName = itemName;
            if (itemName == NULL)
                assert_fail(D_0019E280__pal, 0x227);
            item = *slot;
            id = D_0016E3A8[0]++;
            href = item->href;
            item->id = id;
            if (href != NULL) {
                func_01F06988((s8 *)href);
                func_01EF3318(node, (s32)D_0019E300, &(*slot)->linkOption);
            }
            ++i;
            ++slot;
        } while (i < count);
    }
    menu->count = count;
}
