#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);
extern s32 message_index_find();
extern void *D_0021DDCC;
extern s32 D_221384;

/* Looks up the text for a message id, using the entry's alternate id instead when it has one and
   byte 0x550 of the object at D_0021DDCC is set. */
void func_0045E080(s32 id) {
    s16 alternate_id;
    s32 text_id;

    text_id = id;
    alternate_id = *(s16 *)((message_index_find() << 4) + D_221384 + 6);
    if (alternate_id > 0) {
        text_id = (((u8 *)D_0021DDCC)[0x550] != 0) ? alternate_id : text_id;
    }
    text_get(text_id);
}
