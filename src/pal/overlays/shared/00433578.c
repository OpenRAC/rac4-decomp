#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

extern s32 weapon_get_omega_mod(s32, s32);

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 f4;
    u8 pad5[0xB];
    f32 f10[3];
    f32 f1C[3];
} ShotRecord;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    u8 *pvars;
} Moby;

/* Unpack two vec3 triples into the type-8 entry and add 10x lookup to +0x4. */
void func_00433578(Moby *moby, ShotRecord *entry) {
    if (entry->kind == 8) {
        u8 *p = moby->pvars;
        vec_unpack(entry->f10, moby->position);
        vec_unpack(entry->f1C, moby->position);
        entry->f4 += weapon_get_omega_mod(*(s32 *)(*(u8 **)(p + 0x344) + 0x26E4), 0xF) * 10;
    }
}
