/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SetVariableTag SetVariableTag;
struct SetVariableTag {
    char _p0[0xB4];
    s32 refresh_delay;
    s32 ip_address;
};

s32 web_copy_string(s32, void *, s32);
extern s32 str_set_variable_tag[];

/* Sets a widget's default name and clears its two extra words. */
void set_variable_tag_set_defaults(SetVariableTag *widget) {
    web_copy_string((void *)((u8 *)widget + 0x38), str_set_variable_tag, 0x40);
    widget->refresh_delay = 0;
    widget->ip_address = 0;
}
