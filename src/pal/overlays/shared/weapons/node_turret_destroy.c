#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Cls;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
} Sub;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x298];
    Timer t2F0;
    u8 pad2FC[0x14];
    s32 f310;
    s32 f314;
    u8 pad318[0x24];
    s32 f33C;
    u8 pad340[8];
    Sub *f348;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    Cls *class_data;
    u8 pad28[4];
    u8 hit_slot;
    u8 pad2D[7];
    u16 mode_flags;
    u8 pad36[0x12];
    f32 anim_speed;
    u8 pad4C[0x4C];
    s32 collision;
    u8 pad9C[0x10];
    Vars *pvars;
    u8 padB0[0xC];
    u16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Game;

extern void sound_stop_moby_voices(void *, s32);
extern void func_00474368(void *, s32, s32);
extern s32 level_game_time_pal[];
extern s32 D_002206E8;
/* Hides the turret and its head, records the time of destruction, zeroes its health and enters
   state 7. */
void node_turret_destroy(Moby *m) {
    Vars *v;
    Timer *t;

    m->collision = 0;
    v = m->pvars;
    m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
    t = &v->t2F0;
    sound_stop_moby_voices(m, 1);
    if (v->f348 != 0) {
        v->f348->f34 |= 0x41;
        v->f348->f34 &= 0xEFFF;
        v->f348->f98 = 0;
        sound_stop_moby_voices(v->f348, 1);
    }
    t->f4 = 1;
    t->f8 = level_game_time_pal[0];
    *(s32 *)((u8 *)v + 0x2F0) = D_002206E8;
    *(s32 *)((u8 *)v + 0x50) = 0;
    *(s32 *)((u8 *)v + 0x310) = 0;
    func_00474368(m, 7, -1);
}
