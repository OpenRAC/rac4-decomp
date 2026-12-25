/* cflags: @divpad */
#include "common.h"

#include "vu0.h"
#include "pal/global_002215D0.h"
#include "pal/category_record.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position, rotation;
} Player;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
} Object;

typedef struct {
    vu0_q position, rotation;
    u8 pad20[0x20];
    vu0_q origin, matrix[3], direction;
} Snapshot;

typedef struct {
    s16 frame, duration;
    f32 step;
    s16 item, slot;
    u8 fC, fD;
    s16 fE;
    vu0_q position, rotation;
    u8 f30, active, f32, f33;
    s16 f34, f36;
    s32 f38, f3C;
    u8 f40, pad41[0xF];
    vu0_q origin, matrix[3], direction;
    u8 fA0, padA1[7];
    Object *objects[4];
    s32 args[4], fC8, fCC;
    f32 fD0;
} Menu;

typedef struct { vu0_q rows[3]; } Matrix;
typedef struct { vu0_q position, rotation; } Transform;

typedef struct {
    vu0_q origin, direction, matrix[3];
} Camera;

extern Menu D_00327A60;
extern Camera camera_position;
extern s32 D_00172048[];
extern f32 D_002212D0[2];
extern u32 D_0021F3D4;
s32 D_002208E4 = 0;
s32 D_002208E8 = 0;
s32 D_00220900 = 20;
extern void *local_hero_get(s32);
extern void func_00158868(s32);
extern void func_00489F10(s32);
extern s32 func_00157FA8(void);
extern s32 func_0048A230(s32, s32, s32 *);
extern u32 voice_stream_request(s32, s32, s32, u32, s32);
extern Object *func_004EBF08(s32, s32, s32);
extern void func_0054ADA8(Object *, s32, s32);

/* Save the camera and prepare the selected menu object previews. */
void func_004EBAF8(Player *player)
{
    s32 live;
    s32 id, item, level, i, j;
    s32 status;
    Snapshot *saved;

    if (!player)
        player = local_hero_get(0);
    saved = (Snapshot *)&D_00327A60.position;
    *(Transform *)saved = *(Transform *)&player->position;
    saved->origin = camera_position.origin;
    *(Matrix *)D_00327A60.matrix = *(Matrix *)camera_position.matrix;
    saved->direction = camera_position.direction;
    D_00327A60.fC8 = D_00172048[0];
    D_00327A60.fCC = D_00172048[1];
    D_00327A60.fD0 = D_002212D0[0];
    D_00327A60.fA0 = 0;
    live = 0;
    func_00158868(0xCD);
    func_00489F10(0);
    func_00157FA8();
    if (func_0048A230((s32)&D_002215D0__pal, D_0021F3D4, &status))
        live = status != 0;
    if (!live) {
        D_0021F3D4 = voice_stream_request((s32)&D_002215D0__pal, 0x50, 4, 0, 0);
        D_002208E4 = 1;
        D_002208E8 = 0;
    }
    D_00327A60.duration = (D_00220900 * 5 + 2) / 6;
    D_00327A60.step = 1.0f / D_00220900;
    D_00327A60.f34 = 110;
    D_00327A60.f32 = 1;
    D_00327A60.fE = 1;
    D_00327A60.f40 = 0;
    D_00327A60.frame = 0;
    D_00327A60.fC = 0;
    D_00327A60.fD = 0;
    D_00327A60.f38 = 0;
    D_00327A60.f3C = 0;
    D_00327A60.f36 = 0;
    item = D_00327A60.item;
    id = *(s16 *)((u8 *)weapon_def_get(item, 0) + 0x20);
    level = D_00327A60.slot + 1;
    for (j = 3; j >= 0; j--)
        D_00327A60.objects[j] = 0;
    D_00327A60.objects[0] = func_004EBF08(id, -1, D_00327A60.args[0]);
    if (item == 2)
        D_00327A60.objects[1] = func_004EBF08(id, -1, D_00327A60.args[1]);
    D_00327A60.objects[2] = func_004EBF08(id, -1, D_00327A60.args[2]);
    D_00327A60.objects[3] = func_004EBF08(0x2715, -1, D_00327A60.args[3]);
    D_00327A60.objects[3]->scale = 0.01f;
    for (i = 0; i < 4; i++) {
        Object *obj = D_00327A60.objects[i];
        if (obj && obj->state != 0xFE && obj->state != 0xFD) {
            obj->flags |= 0x41;
            func_0054ADA8(D_00327A60.objects[i], item, level);
        }
    }
    D_00327A60.active = 1;
}
