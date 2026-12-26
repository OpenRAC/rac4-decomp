#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct MobyView {
    char pad0[0x10];
    u128 position;
    u8 state;
    char pad21[0xB];
    u8 hit_slot;
    char pad2D[0x7F];
    void *pvars;
    char padB0[0x50];
} MobyView;

typedef struct DispenserVars {
    s32 f0;
    s32 send_delay;
    s32 hits_left;
    s32 hit_cooldown;
    s32 linked_indices[4];
    MobyView *linked_mobys[4];
} DispenserVars;

typedef struct HitRecordView {
    char pad0[0x3C];
    MobyView *moby;
} HitRecordView;

extern s32 func_L00_005BC980(void *p);
extern void func_L00_005DD4A0(MobyView *o);
extern s32 func_L00_005E8F08(MobyView *o, s32 a, s32 b);
typedef struct MobyArrayPointer {
    MobyView *mobys;
} MobyArrayPointer;

extern MobyArrayPointer moby_array;
extern HitRecordView hit_records[];
s32 linked_moby_dispenser_send_delay = 0;
s32 linked_moby_dispenser_hit_cooldown = 0;

/* Update of a moby with four linked mobys: when one of them is in state 0x50 and the delay has
   passed, switches it to state 0x51 at this moby's position. After three hits the moby is
   removed. */
void linked_moby_dispenser_update(MobyView *moby) {
    DispenserVars *vars = moby->pvars;
    s32 hit;
    s32 i;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->send_delay = linked_moby_dispenser_send_delay;
        vars->hits_left = 3;
        vars->linked_mobys[0] = &moby_array.mobys[vars->linked_indices[0]];
        vars->linked_mobys[1] = &moby_array.mobys[vars->linked_indices[1]];
        vars->linked_mobys[2] = &moby_array.mobys[vars->linked_indices[2]];
        vars->linked_mobys[3] = &moby_array.mobys[vars->linked_indices[3]];
        break;
    case 1:
        if (moby->hit_slot == 0xFF || ((HitRecordView *)((moby->hit_slot << 6) + (u32)hit_records))->moby != moby) {
            hit = 0;
        } else {
            hit = func_L00_005E8F08(moby, 0x800, 0);
        }
        func_L00_005BC980(&vars->hit_cooldown);
        if (hit != 0 && vars->hit_cooldown == 0) {
            moby->hit_slot = 0xFF;
            vars->hit_cooldown = linked_moby_dispenser_hit_cooldown;
            if (--vars->hits_left <= 0) {
                func_L00_005DD4A0(moby);
                return;
            }
        }
        if (vars->linked_mobys[0]->state == 0x50 || vars->linked_mobys[1]->state == 0x50 ||
            vars->linked_mobys[2]->state == 0x50 || vars->linked_mobys[3]->state == 0x50) {
            if (func_L00_005BC980(&vars->send_delay) != 0) {
                vars->send_delay = linked_moby_dispenser_send_delay;
                for (i = 0; i < 4; i++) {
                    if (vars->linked_mobys[i]->state == 0x50) {
                        vars->linked_mobys[i]->state = 0x51;
                        vars->linked_mobys[i]->position = moby->position;
                        vars->linked_mobys[i]->hit_slot = 0xFF;
                        return;
                    }
                }
            }
        }
        break;
    }
}
