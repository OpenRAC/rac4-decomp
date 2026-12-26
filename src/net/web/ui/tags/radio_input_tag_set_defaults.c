/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
extern void libc_memset(void *, s32, s32);
extern s32 web_copy_string(s32, s32, s32);
extern s32 str_radio_input_tag;

// Sets up the object at arg0: copies 0x40 bytes from `str_radio_input_tag`, clears two 0x64-byte buffers, then sets its fields.
void radio_input_tag_set_defaults(u8 *arg0) {
    web_copy_string(arg0 + 0x38, &str_radio_input_tag, 0x40);
    libc_memset(arg0 + 0xBC, 0, 0x64);
    libc_memset(arg0 + 0x120, 0, 0x64);
    *(s32 *)(arg0 + 0xB4) = 0xE;
    *(s32 *)(arg0 + 0x184) = -1;
    *(s32 *)(arg0 + 0x188) = -0x100;
    *(s32 *)(arg0 + 0xB8) = 0;
    *(s32 *)(arg0 + 0x18C) = 0;
    *(s32 *)(arg0 + 0x190) = 0;
    *(s32 *)(arg0 + 0x194) = 0;
}
