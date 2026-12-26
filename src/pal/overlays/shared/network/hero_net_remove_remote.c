#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 *hero_by_player_ntsc[];
extern void message_queue_add(void *);
extern void func_L00_006D5A78(u8 *);
extern void autoaim_table_remove_shared(s32);
extern void func_L00_005DFE40(s32);
extern void vehicle_release_hero(u8 *, s32);
extern void guber_reassign_departed_owner(s32, s32);

static inline u8 *profile(void) {
    return (u8 *)&online_session_state_pal;
}

// slot release
void hero_net_remove_remote(s32 *owner) {
    u8 **slot;
    u8 *obj;
    u8 *state;
    s32 i;

    state = profile() + 0x7F9;
    slot = hero_by_player_ntsc;
    for (i = 0; i < 10; i++, state++, slot++) {
        obj = *slot;
        if (obj == NULL || *(s32 **)(obj + 0x2F28) == NULL || *(s32 **)(obj + 0x2F28) != owner || obj[0x266D] != 0) {
            continue;
        }
        if (*state != 2) {
            *state = 2;
            message_queue_add(owner + 6);
        }
        func_L00_006D5A78(obj);
        autoaim_table_remove_shared(*(s32 *)(obj + 0x2EF0));
        func_L00_005DFE40(*(s32 *)(obj + 0x2EF0));
        *(s32 *)(obj + 0x2EF0) = 0;
        *(s32 *)(obj + 0x2F28) = 0;
        *slot = NULL;
        vehicle_release_hero(obj, *owner);
        guber_reassign_departed_owner(i, *owner);
        return;
    }
}
