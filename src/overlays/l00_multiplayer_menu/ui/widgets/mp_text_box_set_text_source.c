#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern void mp_text_box_wrap_lines(void *);

/* stores arg1 at +0xB78, measures it (or the buffer at +0xB7C when null) into +0xF7C, then calls `mp_text_box_wrap_lines` */
void mp_text_box_set_text_source(u8 *arg0, u8 *arg1) {
    *(u8 **)(arg0 + 0xB78) = arg1;
    if (arg1 != 0) {
        *(s32 *)(arg0 + 0xF7C) = libc_strlen(arg1);
    } else {
        *(s32 *)(arg0 + 0xF7C) = libc_strlen(arg0 + 0xB7C);
    }
    mp_text_box_wrap_lines(arg0);
}
