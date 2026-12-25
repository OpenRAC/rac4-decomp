/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 text_get(s32);
s32 func_00496C90(s32, s32);

/* Looks up the text with the given id and passes it, with the first argument, to func_00496C90. */
void func_00496CB0(s32 a0, s32 text_id) {
    func_00496C90(a0, text_get(text_id));
}
