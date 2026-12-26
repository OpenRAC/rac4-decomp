#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct TypeObj TypeObj;
typedef struct { u8 pad0[0x10]; s32 f10; } TypeState;
typedef struct { u8 pad0[0x24]; TypeState *f24; } PlayerListMoby;
struct TypeObj { u8 pad0[8]; void (*f8)(void); void (*fC)(s32); u8 pad1[0x2F14 - 0x10]; s32 f2F14; };
typedef struct { u8 pad0[8]; void (*f8)(void); void (*fC)(s32); } TypeResult;
extern TypeObj *hero_list_short[];
extern PlayerListMoby *player_moby_lists_short[];
extern s32 is_online_game;
extern s32 D_0021EDD8;

// For each of the 10 slots of `hero_list_short` whose object is missing or does not
// match the id, copy the +0x10 word of the state at +0x24 into the +0x98 word
// of each of its four `player_moby_lists_short` children. Then call the registered callbacks
// (ids 0x263B and 0x265B) as the global state `is_online_game` requires.
void player_mobys_restore_collision_except(s32 owner_id) {
    s32 i, j;
    TypeObj *obj;
    TypeResult *r;
    for (i = 0; i < 10; i++) {
        obj = hero_list_short[i];
        if (obj == 0 || (obj->f2F14 != owner_id && (is_online_game != 0 || D_0021EDD8 != 1 || owner_id < 0))) {
            for (j = 0; j < 4; j++) {
                PlayerListMoby *child = player_moby_lists_short[i * 4 + j];
                if (child != 0) *(s32 *)((u8 *)child + 0x98) = child->f24->f10;
            }
        }
    }
    if (is_online_game == 0 && owner_id == -1) {
        r = class_vtable_get(0x263B, 0, 0xC);
        if (r != 0 && r->f8 != 0) r->f8();
    }
    if (is_online_game == 1) {
        r = class_vtable_get(0x265B, 0, 0x14);
        if (r != 0 && r->fC != 0) r->fC(owner_id);
    }
}
