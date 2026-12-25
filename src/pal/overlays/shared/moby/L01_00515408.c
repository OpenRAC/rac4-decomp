#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0xE8];
    s32 xE8;
    s32 xEC;
    u8 padF0[0x110 - 0xF0];
    s16 x110;
    u8 pad112[2];
    s32 x114;
    s32 x118;
    Moby *x11C;
    u8 pad120[0x13C - 0x120];
    s32 x13C;
} Vars;

struct Moby {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[3];
    s32 x24;
    u8 pad28[0x30 - 0x28];
    u8 x30;
    u8 x31;
    s16 x32;
    u16 x34;
    u8 pad36[2];
    u64 x38;
    u8 pad40[0xAC - 0x40];
    Vars *xAC;
    u8 padB0[0xBC - 0xB0];
    s16 xBC;
    u8 xBE;
    u8 padBF[0x100 - 0xBF];
};

extern s32 current_level;
extern Moby *moby_array;
extern s32 *D_00297780[];

extern void *func_L01_00588BC0(s32 arg0);
extern char *func_0046C1F0(s32 classId, s32 privateSize);
extern void moby_update_bounds(void *object);
extern void moby_delete(Moby *arg0);
extern void path_mover_place_at_start(Moby *moby);

/* First call sets +0xBE bit 0; next binds vars->x11C once (moby or spawn, else `moby_delete`); 0xE/0x22 flags both. */
s32 func_L01_00515408(Moby *moby) {
    Vars *vars;
    Moby *child;
    s32 first;
    s32 *list;

    moby->x30 = 0xFF;
    vars = moby->xAC;
    if ((moby->xBE ^ 1) & 1) {
        moby->xBE |= 1;
        first = 1;
    } else {
        first = 0;
    }
    if (first) {
        return 1;
    }
    if (moby->x20 == 0) {
        if (vars->x114 == -1 && vars->x118 == vars->x114) {
            moby_delete(moby);
            return 1;
        }
        if (vars->xE8 == -1) {
            moby_delete(moby);
            return 1;
        }
        list = D_00297780[vars->xE8];
        if (*list == 0 || vars->x13C >= *list || vars->x13C < 0) {
            moby_delete(moby);
            return 1;
        }
        moby->x20 = 1;
        vars->xEC = -1;
        if (vars->x118 < 0) {
            vars->x11C = func_L01_00588BC0(vars->x114);
            if (vars->x11C != NULL || (vars->x11C = (Moby *)func_0046C1F0(vars->x114, 0x80)) != NULL) {
                vars->x11C->x30 = moby->x30;
                vars->x11C->x32 = moby->x32;
                vars->x11C->x31 = 1;
                vars->x11C->x38 = moby->x38;
                if (vars->x11C->x24 != 0) {
                    moby_update_bounds(vars->x11C);
                } else {
                    moby_delete(moby);
                    return 1;
                }
            } else {
                moby_delete(moby);
                return 1;
            }
        } else {
            vars->x11C = moby_array + vars->x118;
            vars->x11C->x30 = moby->x30;
            child = vars->x11C;
            child->x32 = (child->x32 < 0xFF) ? 0xFF : child->x32;
            vars->x114 = vars->x11C->xBC;
        }
        child = vars->x11C;
        if (child->xBC == 0x269B || child->xBC == 0x269C || child->xBC == 0x26A0 || child->xBC == 0x212B
            || child->xBC == 0x212C) {
            vars->x110 = 0;
        }
        path_mover_place_at_start(moby);
    }
    if (current_level == 0xE || current_level == 0x22) {
        moby->x31 = 0;
        moby->x34 |= 3;
        vars->x11C->x34 |= 2;
        vars->x11C->x34 |= 1;
        vars->x11C->x31 = 0;
        return 1;
    }
    return 0;
}
