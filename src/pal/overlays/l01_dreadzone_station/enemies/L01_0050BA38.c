#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

typedef struct {
    u8 pad0[0x144];
    u8 *x144;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} Slot;

extern Target hit_records[];
extern u8 *hero_pointers[10];
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 game_frame_count;
extern s32 *hero_count_ptr;
extern Slot cameras[];
struct { s32 v[1]; } station_boss_phase_health_floors = { { 0 } };
extern s32 D_002227D4;

extern s32 func_L01_0050C478(u8 *);
extern s32 func_L01_0050C3C0(u8 *);
extern void func_L01_0050C350(u8 *);
extern s32 func_00453D80(void *);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern void func_004E2EF0(s32, s32, u8 *);
extern s32 func_00472E70(s32, s32);
extern s32 moby_handle_hit(void *);
extern void moby_update_tint(u8 *, s32);
extern void func_L00_0061E5D0(u8 *, s32, s32);
extern void func_L00_0065B788(f32);
extern s32 func_L01_005A5EB0(void *);
extern void func_L00_005F3FC8(void *);
extern u8 *func_00511CC0(s32);
extern s32 func_00453CE8(void *);
extern s32 func_L01_0050BEF0(u8 *);
extern void func_00474148(void *, s32, s32, f32);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_L01_00572A68(s32, s32, s32);

/* Per-frame update of the four-phase station boss: scales down some damage sources, shows its
   health bar, records the tracked position every 14 frames, and at each phase's health floor
   changes state and requests a message. Returns 0. */
s32 func_L01_0050BA38(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *damage;
    u8 *hero;
    s32 take_hits;
    s32 i;
    f32 health_floor;
    s32 range;
    s32 message_text;
    s32 message_sound;

    if (func_L01_0050C478(moby) != 0) {
        if (vars[0x5D0] != 0 && func_L01_0050C3C0(moby) != 0) {
            func_L01_0050C350(moby);
        }
        return 0;
    }
    func_00453D80(vars + 0x60F);
    range = *(s32 *)(vars + 0x2F8);
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        damage = NULL;
    } else {
        damage = moby_damage_get(moby, range, 0);
    }
    if (damage != NULL && *(u8 **)(damage + 0x20) != NULL) {
        if (*(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x2106 || *(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x210B) {
            *(f32 *)(damage + 0x2C) *= 0.5f;
        }
        if (*(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x20AB || *(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x20E3) {
            *(f32 *)(damage + 0x2C) *= 0.25f;
        }
        if (vars[0x60F] == 0) {
            func_004E2EF0(0x16, 0, moby);
            vars[0x60F] = func_00472E70(0xC, 0x19);
        }
    }
    take_hits = 1;
    if (*(f32 *)(hero_pointers[0] + 0x2E20) <= 0.0f) {
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1 && *(f32 *)(hero_pointers[1] + 0x2E20) <= 0.0f) {
            take_hits = 0;
        } else if (D_0021E8A4 != 0 || D_0021E8A8 != 1) {
            take_hits = 0;
        }
    }
    if (take_hits) {
        moby_handle_hit(moby);
    } else {
        moby[0x2C] = 0xFF;
    }
    moby_update_tint(moby, 0);
    func_L00_0061E5D0(moby, 7, -1);
    func_L00_0065B788(*(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284));
    func_L01_005A5EB0(moby);
    if (*(s16 *)(vars + 0x2AA) == 0 && *(s32 *)(vars + 0x6C8) <= 0) {
        func_L00_005F3FC8(moby);
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        Slot *e = &cameras[i];
        if (e->x144 == NULL) {
            e->x144 = moby;
            e->x148 = 0;
        }
    }
    vars[0x5FA] = 0;
    hero = func_00511CC0(0);
    func_00453CE8(vars + 0x788);
    if (func_L01_0050BEF0(moby) != 0 && *(f32 *)(hero + 0x2E20) < *(f32 *)(vars + 0x78C)) {
        *(s32 *)(vars + 0x788) = 100;
    }
    *(f32 *)(vars + 0x78C) = *(f32 *)(hero + 0x2E20);
    if (game_frame_count % 14 == 0) {
        *(u128 *)(vars + 0x6D0) = *(u128 *)(vars + 0x6E0);
        *(u128 *)(vars + 0x6E0) = *(u128 *)(vars + 0x6F0);
        *(u128 *)(vars + 0x6F0) = *(u128 *)(vars + 0x310);
    }
    if (*(s32 *)(vars + 0x6C8) > 0) {
        *(s32 *)(vars + 0x50) &= ~1;
    } else {
        *(s32 *)(vars + 0x50) |= 1;
    }
    if (func_L01_0050BEF0(moby) != 0 && moby[0x69] != 4) {
        health_floor = station_boss_phase_health_floors.v[moby[0x69] - 1];
        if (*(f32 *)(vars + 0x280) <= health_floor) {
            *(f32 *)(vars + 0x280) = health_floor;
            if (moby[0x54] != 0x19) {
                func_00474148(moby, 0x19, 8, 0.0f);
            }
            func_00474368(moby, 0x12, -1);
            switch (moby[0x69]) {
            case 1:
                message_text = 0x2ACD;
                message_sound = 0x421;
                break;
            case 2:
                message_text = 0x2AE0;
                message_sound = 0x434;
                break;
            case 3:
                message_text = 0x2ADD;
                message_sound = 0x431;
                break;
            default:
                goto skip;
            }
            func_L01_00572A68(message_text, message_sound, 2);
            *(s32 *)(vars + 0x810) = game_frame_count;
        }
    }
skip:
    if (*(f32 *)(vars + 0x280) <= (f32)D_002227D4 && moby[0x69] == 4) {
        func_L01_00572A68(0x2ADF, 0x433, 2);
    }
    if (*(f32 *)(vars + 0x280) <= 0.0f) {
        if (moby[0x69] != 4) {
            return 0;
        }
        *(f32 *)(vars + 0x280) = 0.0f;
        if (moby[0x54] != 0x1A) {
            func_00474148(moby, 0x1A, 8, 0.0f);
        }
        vars[0x85] = 2;
        func_00474368(moby, 0x1A, 5);
    }
    return 0;
}
