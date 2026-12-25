#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

void func_L00_005C16A8(void *a0, void *a1);
extern u8 text_to_utf8_scratch[];
extern void func_L00_005C16A8(void *, void *);
extern void libc_strncpy(void *, s32, s32);

/* Copies length bytes of game-encoded text into a scratch buffer, ends it with 0 and converts it
   to UTF-8 in the output. From rac3-decomp's func_L39_005958A0. */
void text_to_utf8_n_mp(s32 output, s32 text, s32 length) {
    s32 end;
    end = length;
    libc_strncpy(text_to_utf8_scratch, text, length);
    text_to_utf8_scratch[end] = 0;
    func_L00_005C16A8(text_to_utf8_scratch, output);
}
