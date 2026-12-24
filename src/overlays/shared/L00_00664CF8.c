/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad00[0x38];
    s32 f38;
    s32 f3C;
    u8 pad40[0xBC - 0x40];
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    u8 padF0[0x100 - 0xF0];
} Moby;

typedef struct {
    u8 pad0000[0x40];
    vu0_q forward;
    u8 pad0050[0xA0 - 0x50];
    vu0_q position;
    f32 angle[4];
    u8 pad00C0[0x1970 - 0xC0];
    u8 camera[0x1AFC - 0x1970];
    f32 reach;
    u8 pad1B00[0x2670 - 0x1B00];
    u8 f2670;
    u8 pad2671[0x2EF0 - 0x2671];
    Moby *moby;
} Player;

typedef struct {
    s32 valid;
    u8 pad04[0x10 - 4];
    vu0_q position;
    vu0_q angle;
    s32 f30;
    s32 f34;
    s32 f38;
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 red;
    u8 green;
    u8 blue;
    f32 near_distance;
    f32 far_distance;
    f32 near_strength;
    f32 far_strength;
    s32 character;
    u8 pad58[0x464 - 0x58];
    s32 f464;
    s32 chunk;
} Checkpoint;

typedef struct {
    u8 pad00[0x40];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    u8 pad44[0x2AC - 0x44];
    s32 f2AC;
} SoundSlots;

typedef struct {
    u8 pad00[0x48];
    s16 f48;
} SoundStream;

extern void func_00453608(void *, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_L00_005CF6B8(s32, s32);
extern void func_004706F0(Moby *);
extern void func_0043D780(s32, s32);
extern void func_L00_00665218(void);
extern void func_00457D08(void *, vu0_q *, f32, f32);
typedef struct {
    vu0_q q;
} Vector;

extern Player *D_00343E78[];
extern Checkpoint D_003294F0;
extern Checkpoint D_00329080;
extern SoundSlots D_001D2200;
extern SoundStream D_00206948;
extern s32 D_00247700[];
extern u8 D_0022220C;
extern u8 D_0022220D;
extern u8 D_0022220E;
extern f32 D_00222210;
extern f32 D_00222214;
extern f32 D_00222218;
extern f32 D_0022221C;
extern Moby *D_00222454;
extern Moby *D_0022246C;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void copy_quad(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
}

/* Restores the saved checkpoint: every player's place and settings, the fog, the sound state and the level chunk,
 * then turns the player models and resets the cameras. Without a saved checkpoint it only clears the working copy. */
void func_L00_00664CF8(void) {
    Vector target;
    Player *player;
    Moby *moby;
    s32 character;
    s32 i;

    for (i = 0, player = D_00343E78[0]; i < 10; i++, player = D_00343E78[i]) {
        if (player != 0) {
            player->f2670 = 0xF;
        }
    }
    if (D_003294F0.valid == 0) {
        func_00453608(&D_00329080, 0, 0x470);
        return;
    }
    func_00453718(&D_00329080, &D_003294F0, 0x470);
    for (i = 0, player = D_00343E78[0]; i < 10; i++, player = D_00343E78[i]) {
        if (player != 0) {
            copy_quad(&player->position, &D_003294F0.position);
            player->moby->f38 = D_003294F0.f30;
            player->moby->f3C = D_003294F0.f34;
        }
    }
    D_001D2200.f2AC = D_003294F0.f38;
    D_001D2200.f40 = D_003294F0.f3C;
    D_001D2200.f41 = D_003294F0.f3D;
    D_001D2200.f42 = D_003294F0.f3E;
    D_001D2200.f43 |= 7;
    D_00206948.f48 = D_003294F0.f464;
    if (D_00247700[0] != D_003294F0.chunk) {
        func_L00_005CF6B8(D_003294F0.chunk, D_003294F0.f464);
    }
    D_0022220C = D_003294F0.red;
    D_0022220D = D_003294F0.green;
    D_0022220E = D_003294F0.blue;
    D_00222210 = D_003294F0.near_distance;
    D_00222214 = D_003294F0.far_distance;
    D_00222218 = D_003294F0.near_strength;
    D_0022221C = D_003294F0.far_strength;
    character = D_003294F0.character;
    if (character != 0 && character != 3) {
        s32 kind = 0;

        switch (character) {
        case 1:
            kind = 0x57;
            break;
        case 2:
            kind = 0x1A3;
            break;
        default:
            break;
        }
        for (moby = D_00222454; moby < D_0022246C; moby++) {
            if (moby->kind == kind) {
                break;
            }
        }
    }
    for (i = 0, player = D_00343E78[0]; i < 10; i++, player = D_00343E78[i]) {
        if (player != 0) {
            func_004706F0(player->moby);
            euler_basis(player->moby, player->angle);
            func_0043D780(i, 1);
        }
    }
    func_L00_00665218();
    for (i = 0, player = D_00343E78[0]; i < 10; i++, player = D_00343E78[i]) {
        if (player != 0) {
            target.q = vu0_resize_copy(player->forward, player->reach);
            target.q = vu0_add_xyz(target.q, player->position);
            func_00457D08(player->camera, &target, player->angle[2], 0.0f);
        }
    }
}
