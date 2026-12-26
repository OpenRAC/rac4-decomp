/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 str_xml_3_view[];
#define D_0019E458 (D_0019E458_[0])

/* Returns the address of `str_xml_3`. */
void *xml_message_handler_get_root_tag(void) {
    return &str_xml_3;
}
