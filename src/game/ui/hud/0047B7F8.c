#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { s32 f0, f4, f8, pad[4]; } E;
extern E D_003D7D88[];
extern s32 is_online_game;
extern s32 text_get(s32);
extern s32 func_00496C90(s32, s32);
extern u8 *hero_get_by_index(s32);

/* Puts a message with a text on a player's prompt slot for an owner: returns 2 when the owner
   already holds it with that text, 1 when the free slot is claimed and 0 otherwise. When the
   text is nonzero it is also shown if the player's object has the byte at +0x266D set. */
s32 func_0047B7F8(s32 player, s32 owner, s32 text_id) {
    E *slot = &D_003D7D88[player];
    s32 i;
    u8 *hero;
    s32 t;
    s32 state = 2;
    if (slot->f0 == owner) {
        if (slot->f4 == text_id) {
            if (text_id != 0) {
                hero = hero_get_by_index(player);
                if (hero != 0 && hero[0x266D] != 0) {
                    t = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
                    func_00496C90(t, text_get(text_id));
                }
            }
            slot->f8 = state;
            slot->f4 = text_id;
            return 2;
        }
    }
    if (is_online_game == 0) {
        for (i = 0; i < 10; ) {
            if (i != player && D_003D7D88[i].f0 != 0) return 0;
            i++;
        }
    }
    if (slot->f0 == 0) {
        if (text_id != 0) {
            hero = hero_get_by_index(player);
            if (hero != 0 && hero[0x266D] != 0) {
                t = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
                func_00496C90(t, text_get(text_id));
            }
        }
        slot->f8 = state;
        slot->f0 = owner;
        slot->f4 = text_id;
        return 1;
    }
    return 0;
}
