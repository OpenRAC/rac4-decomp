/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_generic_list_box_tag[];
extern void web_copy_string(char *p, char *src, s32 n);

/* Seed the colour/limit words, copy the 0x40-byte template into the 0x38 block
   and let the object's own +0x5C entry initialise the rest. */
void ui_list_box_set_defaults(char *p)
{
    web_copy_string(p + 0x38, str_generic_list_box_tag, 0x40);
    *(s32 *)(p + 0x2C) = 0xFF00FF00;
    *(s32 *)(p + 0xB4) = 0xFF808080;
    *(s32 *)(p + 0x30) = -1;
    *(s32 *)(p + 0xB8) = -1;
    *(s32 *)(p + 0xC0) = 0;
    *(s32 *)(p + 0xDC) = 0;
    *(s32 *)(p + 0xE0) = 0;
    (*(void (**)(char *))((char *)*(void **)(p + 0xB0) + 0x5C))(p);
}
