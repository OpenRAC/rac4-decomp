/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/effects/owner_marker_hide_from_owner.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type3 Type3;
typedef struct {
    char pad0[0x4C];
    s32 (*get_view_index)(Type3 *);
} Type4;
struct Type3 {
    char pad0[0x14];
    Type4 *methods;
    char pad18[0x2655];
    u8 f266D;
};
typedef struct {
    Type3 *owner;
} Type2;
typedef struct {
    char pad0[0x34];
    u16 mode_bits;
    char pad36[0x76];
    Type2 *pvars;
} Type1;

extern s32 owner_marker_hiding_enabled;
extern s32 current_view;
extern void moby_delete(Type1 *);

/* When the flag at +0x266D of the owner is set and the handler of the owner returns the current
   view index, removes the moby; otherwise clears flag bits 0x41 of the moby. */
void owner_marker_hide_from_owner(Type1 *moby) {
    Type2 *vars = moby->pvars;
    Type3 *owner;

    if (owner_marker_hiding_enabled != 0 && vars != NULL) {
        owner = vars->owner;
        if (owner->f266D != 0 && owner->methods->get_view_index(owner) == current_view) {
            moby_delete(moby);
            return;
        }
    }
    moby->mode_bits &= 0xFFBE;
}
