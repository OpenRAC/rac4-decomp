/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_0014D2C0(s32);
s32 func_0014EDE0(s32 *);
s32 voice_destroy_decoders(void *, void *, void *);

/* Shuts down the voice codec and releases what it holds; does nothing for a null pointer. */
void func_00162C50(void *codec) {
    if (codec != NULL) {
        func_0014D2C0(*(s32 *)codec);
        voice_destroy_decoders((u8 *)codec + 4, (u8 *)codec + 8, (u8 *)codec + 0xC);
        func_0014EDE0(codec);
    }
}
