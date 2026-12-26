#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern s32 message_index_find();
extern void *first_player_pad;
extern s32 message_table_short;

/* Looks up the text for a message id, using the entry's alternate id instead when it has one and
   byte 0x550 of the object at `first_player_pad` is set. */
const char *message_text_get(s32 id) {
    s16 alternate_id;
    s32 text_id;

    text_id = id;
    alternate_id = *(s16 *)((message_index_find() << 4) + message_table_short + 6);
    if (alternate_id > 0) {
        text_id = (((u8 *)first_player_pad)[0x550] != 0) ? alternate_id : text_id;
    }
    return text_get(text_id);
}
