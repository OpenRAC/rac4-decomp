/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/text/text_from_utf8_n_mp.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

void text_from_utf8_mp(void *a0, void *a1);
extern u8 text_from_utf8_scratch[];
extern void text_from_utf8_mp(void *, void *);
extern void libc_strncpy(void *, s32, s32);

/* Copies length bytes of UTF-8 text into a scratch buffer, ends it with 0 and converts it to the
   game character set in the output. From rac3-decomp's func_L39_005958A0. */
void text_from_utf8_n_mp(s32 output, s32 text, s32 length) {
    s32 end;
    end = length;
    libc_strncpy(text_from_utf8_scratch, text, length);
    text_from_utf8_scratch[end] = 0;
    text_from_utf8_mp(text_from_utf8_scratch, output);
}
