/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct FocusLinks FocusLinks;
struct FocusLinks {
    s32 up;
    s32 down;
    s32 left;
    s32 right;
};

s32 xml_node_attribute(s32, void *);
extern s32 ui_focus_up_attribute_name[];
extern s32 str_down[];
extern s32 str_left_2[];
extern s32 str_right_2[];

/* Reads the four attributes naming the focus neighbors of a widget from its markup element. */
void ui_read_focus_links(s32 arg0, FocusLinks *links, s32 element) {
    links->up = xml_node_attribute(element, ui_focus_up_attribute_name);
    links->down = xml_node_attribute(element, str_down);
    links->left = xml_node_attribute(element, str_left_2);
    links->right = xml_node_attribute(element, str_right_2);
}
