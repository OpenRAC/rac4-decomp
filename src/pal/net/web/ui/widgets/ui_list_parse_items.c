/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

extern char str_list_box_tag_cpp[];
extern char str_item[];
extern u8 str_href_9[];
extern u8 str_class_13[];
extern char str_lb_item[];
extern u8 str_name_11[];
extern char str_link_option_5[];
extern u32 web_ui_next_element_id[];
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);
extern s32 xml_node_has_children(void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern s32 xml_find_children(s32, char *, s32 *, s32);
extern u32 ui_list_item_init(void *, u32 *);
extern void html_decode_in_place(s8 *);
extern s32 ui_read_enum_attribute(s32, s32, s32 *);

/* Build list box entries from ITEM nodes and resolve optional links. */
void ui_list_parse_items(ParsedMenu *menu)
{
    s32 nodes[100];
    s32 i;
    s32 count;
    ParsedMenuItem **slot;
    s32 *nodeCursor;

    if (xml_node_has_children((void *)menu->root) == 0)
        assert_fail(str_list_box_tag_cpp, 0x208);
    xml_node_first_child((void *)menu->root);
    i = 0;
    count = xml_find_children(menu->root, str_item, nodes, 100);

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
            *slot = (ParsedMenuItem *)heap_alloc(menu->allocator->arena, sizeof(*item), 0, 0x214, str_list_box_tag_cpp);
            ui_list_item_init(menu, (u32 *)*slot);
            (*slot)->title = (char *)xml_node_value((void *)xml_node_first_child((void *)node));
            (*slot)->href = (char *)xml_node_attribute((void *)node, str_href_9);
            itemClass = (char *)xml_node_attribute((void *)node, str_class_13);
            (*slot)->itemClass = itemClass;
            if ((*slot)->itemClass == NULL)
                (*slot)->itemClass = str_lb_item;
            itemName = (char *)xml_node_attribute((void *)node, str_name_11);
            (*slot)->itemName = itemName;
            if (itemName == NULL)
                assert_fail(str_list_box_tag_cpp, 0x227);
            item = *slot;
            id = web_ui_next_element_id[0]++;
            href = item->href;
            item->id = id;
            if (href != NULL) {
                html_decode_in_place((s8 *)href);
                ui_read_enum_attribute(node, (s32)str_link_option_5, &(*slot)->linkOption);
            }
            ++i;
            ++slot;
        } while (i < count);
    }
    menu->count = count;
}
