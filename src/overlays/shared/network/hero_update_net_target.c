#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_006AA550(void *, void *, void *);
extern void *func_L00_006A99B0(void *);
extern s32 net_id_scramble_key;
extern s32 guber_uid_type_shift_l00;
extern s32 guber_uid_type_mask_l00;
extern s32 null_guber_uid_l00;

/* Drops the hero's references to deleted mobys, then records the network id of what the hero is
   targeting: another hero, a matching guber of class 0x253A, or a null id. */
void hero_update_net_target(u8 *hero) {
    u8 *moby;
    u8 *target_hero;
    u8 *guber;
    u8 *r;
    s32 key;
    struct { u8 b; } active;

    moby = *(u8 **)(hero + 0x1848);
    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        *(u8 **)(hero + 0x1848) = 0;
    }
    moby = *(u8 **)(hero + 0x2DEC);
    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        *(u8 **)(hero + 0x2DEC) = 0;
    }
    moby = *(u8 **)(hero + 0x5F0);
    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        *(u8 **)(hero + 0x5F0) = 0;
    }
    target_hero = func_L00_006A99B0(*(void **)(hero + 0x1848));
    active.b = 0;
    if (target_hero != 0) {
        if (*(s32 *)(target_hero + 0x25CC) != 0x9B) {
            r = *(u8 **)(target_hero + 0x2F28);
            if (r != 0) {
                active.b = *(s32 *)(r + 4) != 0;
            }
        }
    }
    if (active.b != 0) {
        *(s32 *)(*(u8 **)(*(u8 **)(hero + 0x2F28) + 4) + 0x50) =
            *(s32 *)(*(u8 **)(*(u8 **)(target_hero + 0x2F28) + 4) + 0x38) ^ net_id_scramble_key;
    } else {
        guber = ((void *(*)(void *))func_006AA550)(*(void **)(hero + 0x1848));
        if (guber != 0 &&
            ((u32)(*(s32 *)guber & guber_uid_type_mask_l00) >> guber_uid_type_shift_l00) == 6 &&
            ((u8 *(*)(void *))*(void **)(*(u8 **)(guber + 0x14) + 0x10))(guber) != 0 &&
            *(s16 *)(((u8 *(*)(void *))*(void **)(*(u8 **)(guber + 0x14) + 0x10))(guber) + 0xBC) == 0x253A) {
            *(s32 *)(*(u8 **)(*(u8 **)(hero + 0x2F28) + 4) + 0x50) = *(s32 *)guber ^ net_id_scramble_key;
        } else {
            key = net_id_scramble_key;
            *(s32 *)(*(u8 **)(*(u8 **)(hero + 0x2F28) + 4) + 0x50) = null_guber_uid_l00 ^ key;
        }
    }
}
