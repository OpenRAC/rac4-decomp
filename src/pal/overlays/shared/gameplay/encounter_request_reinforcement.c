#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef void *(*Hook)(u8 *);

extern s32 text_id_remap_pal(s32);
extern Hook *class_vtable_get_pal(s32, s32, s32);

/* Flags a member's spawn record for reinforcement and uses up one of the encounter's reserves,
   saving the member's position; unless forced it also starts the cooldown, and it does nothing
   when no reserve is left. Returns 0 only when the record cannot be found or no reserve is left. */
s32 encounter_request_reinforcement(u8 *encounter, u8 *moby, s32 force) {
    Hook *query;
    u8 *record;
    u8 n;

    if (encounter == NULL) {
        return 1;
    }
    if (moby == NULL) {
        return 1;
    }
    query = class_vtable_get_pal(text_id_remap_pal(*(s16 *)(moby + 0xBC)), 0xE, 0x1C);
    if (query == NULL || *query == NULL) {
        return 0;
    }
    record = (*query)(moby);
    if (record == NULL) {
        return 0;
    }
    if (record[0x13] != 0) {
        return 1;
    }
    if (encounter[0x1E2] == 0 && force == 0) {
        return 0;
    }
    encounter[0x1E2]--;
    record[0x13] = 1;
    *(u128 *)(encounter + 0x1D0) = *(u128 *)(moby + 0x10);
    if (force == 0) {
        *(s32 *)(encounter + 0x1F4) = *(f32 *)(encounter + 0x1F0) * 50.0f;
    }
    return 1;
}
