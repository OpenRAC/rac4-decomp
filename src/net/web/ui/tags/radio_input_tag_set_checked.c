#include "common.h"
#include "names/net.h"

// Stores arg1 at offset 0xB8 when the word at offset 0x10 is nonzero.
void radio_input_tag_set_checked(void *arg0, s32 arg1) {
    if (*(s32 *)((u8 *)arg0 + 0x10) != 0) {
        *(s32 *)((u8 *)arg0 + 0xB8) = arg1;
    }
}
