#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void copy_aligned(void *, void *, s32);
extern void hero_queue_slot_sound_event(u8 *, u8, s32, s16, s32, void *);
extern u8 *hero_by_player_ntsc[];

/* Network message handler: copies the 0x28-byte message to the stack and forwards it to the
   addressed player when that player has a live link. */
s32 net_receive_hero_sound_event(s32 unused0, s32 unused1, s32 unused2, void *data) {
    u8 buffer[0x28];
    s32 idx;
    u8 *obj;
    s64 ok;

    copy_aligned(buffer, data, 0x28);
    idx = buffer[2] & 0xF;
    obj = hero_by_player_ntsc[idx];
    ok = 0;
    if (obj != NULL && *(s32 *)(obj + 0x25CC) != 0x9B && *(u8 **)(obj + 0x2F28) != NULL) {
        s32 b = *(u32 *)(*(u8 **)(obj + 0x2F28) + 4) != 0;
        ok = b;
    }
    if ((ok & 0xFF) != 0) {
        hero_queue_slot_sound_event(hero_by_player_ntsc[idx], buffer[3], *(s32 *)(buffer + 8), *(s16 *)buffer, 0, buffer);
    }
    return 0x28;
}
