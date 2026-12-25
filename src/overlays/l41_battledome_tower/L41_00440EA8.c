#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
} Vars;

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[9];
    s8 f9;
    u8 padA[0x23 - 0xA];
    s8 f23;
} Settings;

extern s32 D_0021E694;
extern Settings *D_0021DFF0;

/* Whether an object is off: always while the setting is on, but for kind 10, else by its lowest flag. */
s32 func_L41_00440EA8(Moby *moby) {
    if (D_0021E694 == 1 && D_0021DFF0->f9 != 0 && D_0021DFF0->f23 != 0) {
        if (moby->vars->f4 == 10) {
            return moby->flags & 1;
        }
        return 1;
    }
    return moby->flags & 1;
}
