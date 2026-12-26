#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 player_id;
    s32 f4;
    s32 name[4];
} ListedPlayer;

extern ListedPlayer mp_listed_players_short[];
extern s32 game_room_has_player(void *, s32);

// Rebuild the list of menu entries at +0xE0C that pass `game_room_has_player`.
void player_picker_menu_refresh_listed_players(void *arg0) {
    u8 *p = (u8 *)arg0;
    s32 **ptrs;
    s32 *ids;
    s32 i;
    if (*(u8 *)(p + 0xE04) != 0) {
        if (*(u8 *)(p + 0x26C) != 0) {
            *(s32 *)(p + 0xE08) = 0;
        } else {
            *(u8 *)(p + 0xE04) = 0;
            *(s32 *)(p + 0xE08) = 0;
            ptrs = (s32 **)(p + 0xE38);
            ids = (s32 *)(p + 0xE0C);
            for (i = 0; i < 11; i++) {
                if (mp_listed_players_short[i].player_id >= 0 && game_room_has_player(arg0, mp_listed_players_short[i].player_id) == 0) {
                    *(s32 **)((u32)ptrs + (*(s32 *)(p + 0xE08) << 2)) = mp_listed_players_short[i].name;
                    *(s32 *)((u32)ids + (*(s32 *)(p + 0xE08) << 2)) = mp_listed_players_short[i].player_id;
                    *(s32 *)(p + 0xE08) = *(s32 *)(p + 0xE08) + 1;
                }
            }
        }
    }
}
