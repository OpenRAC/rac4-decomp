/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x2E];
    s8 x2E;
    u8 pad2F;
    s16 x30;
    s16 x32;
    s16 x34;
    u8 pad36[0x10];
    u8 x46;
    u8 pad47[0x69];
} __attribute__((aligned(16))) HeldItemRecord;

typedef struct {
    u8 pad0[0x7E8];
    void *slot[2];
} Slots;

extern s32 hero_item_moby_joints[];
extern HeldItemRecord *weapon_def_get_pal(s32, s32);
extern void func_00515B28(u8 *);
extern s32 rand_int_pal(s32, s32);
extern void hero_set_anim(u8 *, s32, s32, s32, f32);
extern void moby_fade_out_anim_layer(void *, void *, s32);
extern void *moby_add_anim_layer(u8 *, s32, s32, s32, f32, s32, s32);

/* Sets up the hero's held item (given or current): loads its record, starts the matching hero
   animation, or creates or removes up to two item mobys. */
void hero_equip_item_mobys(u8 *hero, s32 item_id) {
    HeldItemRecord info;
    void **slot;
    s32 *joints;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 anim_arg;
    s32 i;
    s32 v;

    if (item_id == -1) {
        item_id = *(s32 *)(hero + 0x2318);
    }
    if (item_id == -1 || item_id == 0) {
        return;
    }
    *(s32 *)(hero + 0x2DD8) = item_id;
    info = *weapon_def_get_pal(item_id, 0);
    a = info.x30;
    if (*(s32 *)(hero + 0x25D4) == 12 || hero[0x2ECD] != 0) {
        b = info.x34;
    } else {
        b = info.x32;
    }
    v = info.x46;
    if (*(s32 *)(hero + 0x25CC) != 2 || *(s32 *)(hero + 0x2318) == 2) {
        hero[0x265A] = 1;
    }
    hero[0x2658] = v;
    anim_arg = 0;
    c = -1;
    if (info.x2E == 0) {
        c = 9;
        anim_arg = 7;
    } else if (a == 60 || item_id == 3) {
        c = 2;
    } else if (item_id == 2) {
        c = 7;
    }
    d = c;
    if (d <= -1) {
        d = 9;
    }
    func_00515B28(hero);
    *(s32 *)(hero + 0x1870) = rand_int_pal(75, 100);
    if ((*(s32 *)(hero + 0x25D4) == 0 || *(s32 *)(hero + 0x25D4) == 6) && hero[0x2660] == 0 && hero[0x2ECD] == 0 &&
        *(s32 *)(hero + 0x2318) != 2 && *(s32 *)(hero + 0x2318) != 13 && *(s32 *)(hero + 0x2318) != 6) {
        *(s32 *)(hero + 0x2DD4) = a;
        hero_set_anim(hero, a, anim_arg, 0, (f32)c);
        *(s32 *)(hero + 0x7F4) = 1;
        return;
    }
    if (*(s32 *)(hero + 0x25D4) == 15 && *(s32 *)(hero + 0x2318) == 2) {
        return;
    }
    i = 0;
    if (b == -1) {
        slot = (void **)(hero + 0x7E8);
        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                moby_fade_out_anim_layer(*(void **)(hero + 0x2EF0), *slot, 0);
                *slot = 0;
            }
            *(s32 *)(hero + 0x7F4) = 0;
            slot++;
        }
        return;
    }
    joints = hero_item_moby_joints;
    for (; i < 2; i++) {
        if (i == 1 && hero[0x2671] != 2) {
            break;
        }
        v = *(s32 *)(hero + 0x2318);
        if (v == 13 || v == 16) {
            b = 0x57;
        }
        if (((Slots *)hero)->slot[i] == 0 && *(s32 *)(hero + 0x2318) != 16) {
            u8 *m = *(u8 **)(hero + 0x2EF0);

            ((Slots *)hero)->slot[i] = moby_add_anim_layer(m, *(s32 *)((b << 2) + *(u8 **)(m + 0x24) + 0x48), b, d, 0.0f,
                                                   joints[i], 0xFF);
        }
    }
}
