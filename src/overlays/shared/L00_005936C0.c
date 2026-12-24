/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 sound;
    s32 min;
    s32 range;
    s32 timer;
    s32 handle;
} Vars;

typedef struct {
    u8 pad0[0x8];
    Vars *vars;
    u8 pad0C[0x34];
    vu0_q position;
    vu0_q matrix[4];
} Zone;

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0x2F];
    Zone *owner;
    u8 pad44[0x10];
    s32 flags;
} Sound;

extern vu0_q D_0022C9C0[];
extern u8 *D_002222EC;
extern s32 func_L00_00695380(vu0_q, f32);
extern Sound *func_00453EB0(s16);
extern s32 func_004534D0(s32 *);
extern s32 func_L00_0066D510(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_00472560(s32);
extern void func_004E1AE8(s32);

static __inline__ s32 sound_alive(Zone *zone, s16 handle) {
    s32 alive = 0;
    Sound *sound = func_00453EB0(handle);
    if (sound != 0 && zone == sound->owner) {
        if (sound->playing) {
            alive = 1;
        }
    }
    return alive;
}

/* Keeps the looping sound of a box zone playing while the camera is inside the box, and stops it
 * once the camera leaves. */
void func_L00_005936C0(Zone *zone) {
    Vars *vars = zone->vars;
    s32 flags = 0x19;
    vu0_q local = vu0_sub_xyz(D_0022C9C0[0], zone->position);
    local = vu0_set_w(local, vu0_w_bits(0));
    local = vu0_turn(local, zone->matrix);
    if (func_L00_00695380(local, 1.00001001f)) {
        if (D_002222EC[vars->sound * 32 + 0x18]) {
            flags |= 4;
        }
        if (!sound_alive(zone, vars->handle)) {
            if (func_004534D0(&vars->timer)) {
                vars->handle = func_L00_0066D510(vars->sound, flags, (s32)zone, 0x400);
                if (vars->range > 0) {
                    vars->timer = (s32)((vars->min + func_00472560(vars->range - vars->min)) * 60.0f);
                }
            } else {
                vars->handle = -1;
            }
        } else {
            Sound *sound = func_00453EB0(vars->handle);
            if (sound != 0) {
                sound->flags = flags;
            }
        }
    } else {
        Sound *sound = func_00453EB0(vars->handle);
        if (sound != 0 && zone == sound->owner && sound->playing) {
            func_004E1AE8(vars->handle);
            vars->handle = -1;
        }
    }
}
