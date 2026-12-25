/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/effects/L01_004277E8.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Type3 Type3;
typedef struct {
    char pad0[0x4C];
    s32 (*f4C)(Type3 *);
} Type4;
struct Type3 {
    char pad0[0x14];
    Type4 *f14;
    char pad18[0x2655];
    u8 f266D;
};
typedef struct {
    Type3 *f0;
} Type2;
typedef struct {
    char pad0[0x34];
    u16 f34;
    char pad36[0x76];
    Type2 *fAC;
} Type1;

extern s32 D_0021E818;
extern s32 current_view;
extern void moby_delete(Type1 *);

/* When the flag at +0x266D of the owner is set and the handler of the owner returns the current
   view index, removes the moby; otherwise clears flag bits 0x41 of the moby. */
void func_L01_00426B70(Type1 *moby) {
    Type2 *vars = moby->fAC;
    Type3 *owner;

    if (D_0021E818 != 0 && vars != NULL) {
        owner = vars->f0;
        if (owner->f266D != 0 && owner->f14->f4C(owner) == current_view) {
            moby_delete(moby);
            return;
        }
    }
    moby->f34 &= 0xFFBE;
}
