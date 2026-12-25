#include "common.h"
#include "pal/global_00222894.h"
#include "names/level_02.h"
#include "names/resident_data.h"

extern u8 *D_00222794;

typedef struct State {
    s32 f0;
    u8 pad4[0x18];
    s32 f1C;
    u8 pad20[0x4C];
    s16 time_limit_seconds;
    u8 pad6E[2];
    f32 difficulty_time_scale[5];
    s16 timer;
    u8 pad86[2];
    u8 required_left;
    u8 passed_count;
    u8 node_count;
} State;

typedef struct Obj {
    u8 pad0[0x31];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x76];
    State *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Obj;

extern s32 game_difficulty;
extern u8 *D_002227AC;
void *checkpoint_course = 0;

s32 func_L02_004CD488(Obj *o);
void func_L02_00538488(Obj *o);
void func_L02_00544188(Obj *, s32, s32);

/* Starts the course: sets the timer from its seconds and the difficulty factor, counts the class
   0x2117 mobys and the required ones, records in each predecessor the index of the node that
   follows it, and enters state 1. */
void func_L02_004CC170(Obj *moby) {
    State *pvars = moby->fAC;
    Obj *node;
    s32 previous_index;
    s32 node_index;
    u8 *base;
    State *previous_pvars;

    checkpoint_course = moby;
    *((u8 *)moby + 0x31) = 0;
    *(u16 *)((u8 *)moby + 0x34) |= 1;
    *(s16 *)((u8 *)pvars + 0x84) = pvars->time_limit_seconds * 60.0f;
    *(s16 *)((u8 *)pvars + 0x84) = *(s16 *)((u8 *)pvars + 0x84) * pvars->difficulty_time_scale[game_difficulty];
    pvars->required_left = 0;
    pvars->node_count = 0;
    for (node = (Obj *)D_00222794; (u8 *)node < D_002227AC; node = (Obj *)((u8 *)node + 0x100)) {
        if (node->fBC == 0x2117) {
            pvars->node_count++;
            if (func_L02_004CD488(node) != 0) {
                pvars->required_left++;
            }
            base = D_00222794;
            previous_index = node->fAC->f0;
            node_index = ((u8 *)node - base) >> 8;
            if (previous_index != -1) {
                previous_pvars = ((Obj *)(base + (previous_index << 8)))->fAC;
                if (previous_pvars != 0) {
                    previous_pvars->f1C = node_index;
                }
            }
        }
    }
    pvars->passed_count = 0;
    func_L02_00538488(moby);
    func_L02_00544188(moby, 1, -1);
}
