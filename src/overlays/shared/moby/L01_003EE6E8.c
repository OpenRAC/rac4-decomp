#include "common.h"
#include "names/level_01.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Obj {
    char pad0[0x10];
    u128 f10;
    u8 f20;
    char pad21[0xB];
    u8 f2C;
    char pad2D[0x7F];
    void *fAC;
    char padB0[0x50];
} Obj;

typedef struct DispenserVars {
    s32 f0;
    s32 send_delay;
    s32 hits_left;
    s32 hit_cooldown;
    s32 linked_indices[4];
    Obj *linked_mobys[4];
} DispenserVars;

typedef struct Type2 {
    char pad0[0x3C];
    Obj *f3C;
} Type2;

extern s32 func_L00_005BC980(void *p);
extern void func_L00_005DD4A0(Obj *o);
extern s32 func_L00_005E8F08(Obj *o, s32 a, s32 b);
typedef struct Type3 {
    Obj *f0;
} Type3;

extern Type3 moby_array;
extern Type2 hit_records[];
s32 D_00220E58 = 0;
s32 D_00220E5C = 0;

/* Update of a moby with four linked mobys: when one of them is in state 0x50 and the delay has
   passed, switches it to state 0x51 at this moby's position. After three hits the moby is
   removed. */
void func_L01_003EE6E8(Obj *moby) {
    DispenserVars *vars = moby->fAC;
    s32 hit;
    s32 i;

    switch (moby->f20) {
    case 0:
        moby->f20 = 1;
        vars->send_delay = D_00220E58;
        vars->hits_left = 3;
        vars->linked_mobys[0] = &moby_array.f0[vars->linked_indices[0]];
        vars->linked_mobys[1] = &moby_array.f0[vars->linked_indices[1]];
        vars->linked_mobys[2] = &moby_array.f0[vars->linked_indices[2]];
        vars->linked_mobys[3] = &moby_array.f0[vars->linked_indices[3]];
        break;
    case 1:
        if (moby->f2C == 0xFF || ((Type2 *)((moby->f2C << 6) + (u32)hit_records))->f3C != moby) {
            hit = 0;
        } else {
            hit = func_L00_005E8F08(moby, 0x800, 0);
        }
        func_L00_005BC980(&vars->hit_cooldown);
        if (hit != 0 && vars->hit_cooldown == 0) {
            moby->f2C = 0xFF;
            vars->hit_cooldown = D_00220E5C;
            if (--vars->hits_left <= 0) {
                func_L00_005DD4A0(moby);
                return;
            }
        }
        if (vars->linked_mobys[0]->f20 == 0x50 || vars->linked_mobys[1]->f20 == 0x50 ||
            vars->linked_mobys[2]->f20 == 0x50 || vars->linked_mobys[3]->f20 == 0x50) {
            if (func_L00_005BC980(&vars->send_delay) != 0) {
                vars->send_delay = D_00220E58;
                for (i = 0; i < 4; i++) {
                    if (vars->linked_mobys[i]->f20 == 0x50) {
                        vars->linked_mobys[i]->f20 = 0x51;
                        vars->linked_mobys[i]->f10 = moby->f10;
                        vars->linked_mobys[i]->f2C = 0xFF;
                        return;
                    }
                }
            }
        }
        break;
    }
}
