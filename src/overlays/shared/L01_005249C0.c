/* cflags: -mvu0-use-vf0-vf2 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

/* A matrix row from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, f32 first, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(first, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

typedef struct {
    u32 x;
    u32 y;
    u32 z;
    u8 pC[0x10 - 0xC];
    f32 f10;
    f32 f14;
    f32 f18;
    struct AngleOverride *angle_override;
} CameraSpawnRecord;

struct AngleOverride {
    u8 p0[0x24];
    f32 f24;
    f32 f28;
};

typedef struct HeroVars {
    u8 p0[0x672];
    u8 f672;
    u8 p673[0x679 - 0x673];
    u8 f679;
    u8 p67A[0x688 - 0x67A];
    u8 f688;
    u8 p689[0x6D4 - 0x689];
    s32 f6D4;
} HeroVars;

typedef struct Player {
    u8 p0[0xAC];
    HeroVars *vars;
} Player;

typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1C[0x50 - 0x1C];
    s32 f50;
    u8 p54[0x1D0 - 0x54];
    Player *members[4];
    u8 f1E0[16];
} Squad;

typedef struct {
    vu0_q m[3];
    vu0_q pos;
    f32 angle[4];
    u8 p50[0x84 - 0x50];
    s16 record_index;
    u8 p86[0x9C - 0x86];
    s32 frames_placed;
    s32 message_sent;
} Moby;

extern CameraSpawnRecord *level_camera_records;
extern u8 mission_just_first_completed;
extern s32 current_level[1];
extern s16 D_0024AD4C[];
extern u32 D_002228E0[];
extern s32 game_frame_count[1];
extern s32 D_0024AEF0[];
extern Squad *squad_get(void);
extern s32 ui_player_get_mode(s32);
extern void message_request(s32, s32, s32, s32, f32, f32, f32, f32);

/* Places the object at its spawn record, turned by the record's angles, and in level 10 sends a message once to a
 * player who has not had it. */
void func_L01_005249C0(Moby *obj) {
    CameraSpawnRecord *record = &level_camera_records[obj->record_index];
    struct AngleOverride *angles = record->angle_override;
    f32 *angle;
    s32 i;
    s32 phase;
    vu0_q xy;
    vu0_q zw;

    if (mission_just_first_completed != 0) {
        mission_just_first_completed = 0;
    }
    phase = obj->frames_placed + 1;
    obj->frames_placed = phase;
    angle = obj->angle;
    if (current_level[0] == 10 && phase >= 3 && obj->message_sent == 0 && D_0024AD4C[0] == 0) {
        for (i = 0; i < 4; i++) {
            Player *player = squad_get()->members[i];

            if (player != 0) {
                HeroVars *vars = player->vars;
                Squad *list = squad_get();

                if ((list->f1E0[vars->f672 * 4] ^ 1) & 1) {
                    u8 kind = vars->f679;

                    if (kind == 1 && vars->f688 == 0) {
                        list->f18 = game_frame_count[0];
                        vars->f6D4 = 0x27A9;
                        list->f50 = game_frame_count[0];
                        message_request(0x27A9, 0x14A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                        obj->message_sent = kind;
                        break;
                    }
                }
            }
        }
    }
    xy = vu0_load_pair(record->x, record->y);
    zw = vu0_load_pair(record->z, D_002228E0[0]);
    obj->pos = vu0_set_xyz(obj->pos, vu0_join(xy, zw));
    if (angles->f24 == 0.0f && angles->f28 == 0.0f) {
        obj->angle[0] = record->f10;
        obj->angle[1] = record->f14;
        obj->angle[2] = record->f18;
    } else {
        obj->angle[0] = 0;
        obj->angle[1] = angles->f24;
        obj->angle[2] = angles->f28;
    }
    euler_basis(obj->m, obj->angle[0], angle);
    if (ui_player_get_mode(0) != 3) {
        D_0024AEF0[0] = 1;
    }
}
