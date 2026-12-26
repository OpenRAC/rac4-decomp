/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "network_string.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_select_tag[];

typedef struct NetworkDefaults73 {
    u8 prefix[0x2C];
    s32 marker;
    u32 color;
    u8 baseTail[0x80];
    s32 mode;
    s32 enabled;
    f32 fraction;
    s32 fieldC0;
    s32 fieldC4;
    s32 fieldC8;
    s32 fieldCC;
    s32 fieldD0;
    s32 flagD4;
    s32 markerD8;
    u32 colorDC;
    u32 colorE0;
    s32 colorE4;
    s32 flagE8;
    s32 flagEC;
    s32 fieldF0;
} NetworkDefaults73;

/* The +0xBC field is parsed as a float by `ui_read_float_attribute`. */
/* Initializes a network record. */
void select_tag_set_defaults(NetworkDefaults73 *p)
{
    web_copy_string((char *)p + 0x38, str_select_tag, 0x40);
    p->mode = 14;
    p->enabled = 1;
    p->flagD4 = p->fieldF0 = p->fieldC0 = p->fraction = 0;
    p->marker = p->markerD8 = -1;
    p->color = 0xFF0000FF;
    p->colorE0 = p->colorDC = 0xFF00FF00;
    p->colorE4 = -256;
    p->flagEC = p->flagE8 = p->fieldD0 = p->fieldCC = p->fieldC8 = p->fieldC4 = 0;
}
