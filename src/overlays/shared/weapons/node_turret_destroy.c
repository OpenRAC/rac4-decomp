#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct NodeTurretVars NodeTurretVars;
typedef struct DestroyedTimer DestroyedTimer;

struct DestroyedTimer {
    s32 f0;
    s32 f4;
    s32 destroyed_time;
};

struct Type1 {
    u8 f0[0x34];
    u16 f34;
    u8 f36[0x62];
    s32 f98;
    u8 f9C[0x10];
    NodeTurretVars *fAC;
};

struct NodeTurretVars {
    u8 f0[0x50];
    s32 health;
    u8 f54[0x29C];
    DestroyedTimer f2F0;
    u8 f2FC[0x14];
    s32 f310;
    u8 f314[0x34];
    Type1 *head_moby;
};

extern void func_L00_0066CCE8(void *, s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 guber_uid_none;
extern s32 level_game_time[];

/* Hides the turret and its head, records the time of destruction, zeroes its health and enters
   state 7. */
void node_turret_destroy(Type1 *moby) {
    NodeTurretVars *pvars = moby->fAC;
    DestroyedTimer *timer = &pvars->f2F0;

    moby->f98 = 0;
    moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
    func_L00_0066CCE8(moby, 1);
    if (pvars->head_moby != 0) {
        pvars->head_moby->f34 |= 0x41;
        pvars->head_moby->f34 &= 0xEFFF;
        pvars->head_moby->f98 = 0;
        func_L00_0066CCE8(pvars->head_moby, 1);
    }
    timer->f4 = 1;
    timer->destroyed_time = level_game_time[0];
    pvars->f310 = 0;
    pvars->health = 0;
    pvars->f2F0.f0 = guber_uid_none;
    moby_set_state_level((u8 *)moby, 7, -1);
}
