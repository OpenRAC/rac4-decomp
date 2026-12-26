/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 str_name_2[];
extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_parent(s32 *arg0);
extern s32 xml_node_attribute(s32, void *);
extern void **form_tag_module_get(void);

/* Climbs from the node to the enclosing FORM element and returns the form in the 256-entry list
   that has its name, or 0. */
void *select_tag_find_form(s32 a0, s32 *node, void **forms)
{
    void **form_module;
    void *e;
    s32 i;
    s32 form_name;

    form_module = form_tag_module_get();
    while (!(*(s32 (**)(void *, s32 *))((u8 *)*form_module + 0x18))(form_module, node)) {
        node = (s32 *)xml_node_parent(node);
        if (!node) return 0;
    }
    form_name = xml_node_attribute((s32)node, str_name_2);
    for (i = 0; i < 0x100; i++) {
        e = forms[i];
        if (e) {
            e = (void *)(*(s32 (**)(void *))(*(u8 **)((u8 *)e + 0xB0) + 0x3C))(e);
            if (!libc_strcmp((const char *)e, (const char *)form_name)) return forms[i];
        }
    }
    return 0;
}
