/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
} Type1;

extern void *hero_find_by_uid(u32 id);
extern s32 object_id_none[];
extern s32 net_id_scramble_key_short[];

/* When the object's linked record is live, look up the keyed owner and copy its +0x2EF0 into +0x1848. */
void hero_sync_remote_target(u8 *arg0) {
    Type1 ok;
    u32 id;
    void *r;

    ok.f0 = 0;
    if (arg0 != 0 && *(s32 *)(arg0 + 0x25CC) != 0x9B && *(u8 **)(arg0 + 0x2F28) != 0) {
        ok.f0 = *(s32 *)(*(u8 **)(arg0 + 0x2F28) + 4) != 0;
    }
    if (ok.f0 == 0) {
        return;
    }
    if (*(u8 *)(arg0 + 0x266D) != 0) {
        return;
    }
    id = *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x2F28) + 4) + 0x50) ^ net_id_scramble_key_short[0];
    if (id == object_id_none[0]) {
        return;
    }
    r = hero_find_by_uid(id);
    if (r == 0) {
        return;
    }
    *(s32 *)(arg0 + 0x1848) = *(s32 *)((u8 *)r + 0x2EF0);
}
