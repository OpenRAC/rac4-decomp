/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DataTag DataTag;
struct DataTag {
    char _p0[0xB8];
    s32 allow_navigation;
};

void web_copy_string(s32, void *, s32);
extern s32 str_data_tag[];

/* Sets the word at +0xB8 to 1. */
void data_tag_set_defaults(DataTag *self) {
    web_copy_string((void *)((u8 *)self + 0x38), str_data_tag, 0x40);
    self->allow_navigation = 1;
}
