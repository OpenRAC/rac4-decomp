/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

/* Every direct PAL caller passes 4 as the last integer argument.
 * The queue routine does not use it. */
void target_marker_add(s32 player, void *object, u32 color, const vu0_q *pos,
                       s32 a4, s32 a5, s32 unused, f32 f10, f32 f1C, f32 f28,
                       f32 f30, f32 f34, f32 f38, f32 f3C);

typedef struct {
    s32 f0;
    s32 f4;
    f32 f8;
    f32 fC;
} PalPlayerEffect;

typedef struct {
    u8 pad00[0x400];
    PalPlayerEffect effect;
    u8 pad410[0x60];
} PalPlayerEffectSlot;

typedef void (*PalPlayerEffectCallback)(s32 index);

extern u8 cameras[];

void func_L01_0051F7E0(s32 index, s32 flag, f32 a, f32 b);
void func_L01_00524958(s32 index);
void func_L01_00537B20(s32 index, PalPlayerEffectCallback callback);

typedef struct Player Player;

typedef struct {
    u8 pad00[0x4C];
    s32 (*index)(Player *);
} PlayerVTable;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

struct Player {
    u8 pad00[0x14];
    PlayerVTable *vt;
    u8 pad18[8];
    vu0_q forward;
    u8 pad30[0xA0 - 0x30];
    vu0_q position;
    u8 padB0[0x1848 - 0xB0];
    Target *target;
    u8 pad184C[0x1AE0 - 0x184C];
    s32 active;
    u8 pad1AE4[0x1B08 - 0x1AE4];
    f32 angle;
    s32 count;
    u8 pad1B10[0x25CC - 0x1B10];
    s32 state;
};

typedef struct {
    u8 pad00[0x86];
    s16 mode;
} View;

typedef struct {
    u8 pad00[0x50];
    View *view;
    u8 pad54[0x470 - 0x54];
} PlayerSlot;

extern u32 hud_pulse_color(f32 *, s32 *, s32, f32);

/* Check the current view before queuing the pulsing marker. */
void shock_cannon_queue_target_marker(void *object, Player *p, void *context)
{
    vu0_q dot[1];
    vu0_q delta;
    s32 inFront;
    u32 color;
    PlayerSlot *slots;

    if (p->state != 29 && !p->active)
        goto reset;
    if (!context)
        goto reset;

    slots = (PlayerSlot *)cameras;
    if (slots[p->vt->index(p)].view->mode == 23 ||
        slots[p->vt->index(p)].view->mode == 19 ||
        slots[p->vt->index(p)].view->mode == 20)
        goto reset;

    inFront = 0;
    if (p->target) {
        delta = vu0_sub_xyz(p->target->position, p->position);
        dot[0] = vu0_dot_xyz(delta, p->forward);
        inFront = 0.0f <= vu0_read_x(dot[0]);
    }
    color = hud_pulse_color(&p->angle, &p->count, inFront, 150.0f);
    target_marker_add(p->vt->index(p), object, color, NULL, 4, -1, 4,
                      1.0f, 1.57079637f, 90.0f, 0.5f, 0.5f, 30.0f, 50.0f);
    return;

reset:
    p->angle = 0.0f;
    p->count = 0;
}
