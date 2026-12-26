/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt,...);
extern void *xml_node_create(s32 a, s32 pool);
extern void *xml_node_add_child();
extern void xml_node_set_attribute(void *a, s32 b, s32 c);
extern s32 xml_node_parent(s32 *arg0);
extern void *xml_pool_create(s32);
extern char xml_dump_blank_lines[];
extern char xml_error_banner_line[];
extern char xml_parse_error_line[];
extern char str_there_are_at_least_two_tags[];
extern char xml_root_tag_error_line[];
extern char xml_dom_not_allowed_message[];

/* XML tree builder's element handler: opens a child element with its attributes, or closes the
   current one. Returns 2 after logging an error if the tree is already complete. */
s32 xml_dom_element(s32 *builder, s32 name, s32 *attributes, u32 kind) {
    s32 v;

    v = builder[0];
    v = *(s32 *)v;
    if (v != 0) {
        libc_printf(xml_dump_blank_lines);
        libc_printf(xml_error_banner_line);
        libc_printf(xml_error_banner_line);
        libc_printf(xml_parse_error_line);
        libc_printf(str_there_are_at_least_two_tags);
        libc_printf(xml_root_tag_error_line);
        libc_printf(xml_dom_not_allowed_message);
        libc_printf(xml_error_banner_line);
        libc_printf(xml_error_banner_line);
        libc_printf(xml_dump_blank_lines);
        return 2;
    }
    if (kind == 0 || kind == 2) {
        if (builder[1] != 0) {
            name = (s32)xml_node_add_child(builder[1]);
        } else {
            name = (s32)xml_node_create(name, (s32)xml_pool_create(builder[2]));
        }
        if (attributes != NULL && attributes[0] != 0) {
            do {
                xml_node_set_attribute((void *)name, attributes[0], attributes[1]);
                attributes += 2;
            } while (attributes[0] != 0);
        }
        builder[1] = name;
    }
    if (kind - 1 < 2) {
        name = xml_node_parent((s32 *)builder[1]);
        if (name != 0) {
            builder[1] = name;
        } else {
            *(s32 *)builder[0] = builder[1];
            builder[1] = 0;
        }
    }
    return 0;
}
