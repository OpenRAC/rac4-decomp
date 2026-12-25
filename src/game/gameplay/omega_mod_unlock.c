#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u16 f0;
    u16 f2;
    u32 f4;
    u32 f8;
} Type1;

extern s32 message_request(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
extern void mod_pickup_popup_show(s16 id, s32 slot, s32 duration);
extern void *func_00549B00(s32 arg0);
extern s32 omega_mod_equip(void *, s32, s32);
extern s32 current_level;
extern s32 is_online_game;
extern u32 omega_mod_bits[];
extern Type1 message_records;
extern u32 D_0021DA70;

/* Unlocks an omega mod (1 to 8). The first time outside mode 1 it also records and queues a
   message; it can then announce the mod and fit it to a weapon of 2 or above. */
void omega_mod_unlock(u8 *inventory, s32 mod, s32 popup_slot, s32 weapon)
{
    if ((u32)(mod - 1) < 8) {
        *(u16 *)(inventory + 0x2A) |= omega_mod_bits[mod];
        if (is_online_game != 1 && message_records.f0 == 0) {
            message_records.f0++;
            if (D_0021DA70 > message_records.f4) {
                message_records.f4 = D_0021DA70;
            }
            message_records.f8 = message_records.f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
            message_request(0x2578, 0, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        }
        if (popup_slot >= 0) {
            mod_pickup_popup_show(*(s16 *)((u8 *)func_00549B00(mod) + 0x18), popup_slot, 0xC8);
        }
        if (weapon >= 2) {
            omega_mod_equip(inventory, weapon, mod);
        }
    }
}
