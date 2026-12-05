/* PAL SCES_532.85 near miss.
 * BYTES 10/76 (4 words differ). The final return sequence differs in all 13 PAL placements. Every
 * pointer-table relocation matches.
 * Uses the tracked player_slots.h pointer-array declaration and the boolean return observed at the callers.
 * Follows the two associated pointers before comparing the signed object class to 0x20AE. The typed rewrite
 * preserves the previous object bytes.
 * Run python3 tools/check_func.py --version pal func_L01_00653F88
 * nonmatching/pal/shared/func_L01_00653F88.c --diff from the official clone.
 */
#include "common.h"

#include "pal/player_slots.h"

typedef struct {
    u8 pad00[0xBC];
    s16 oclass;
} AssociatedMoby;

typedef struct {
    u8 pad00[0x2B0];
    AssociatedMoby *moby;
} PlayerAssociation;

typedef struct {
    u8 pad00[0x2EF4];
    PlayerAssociation *association;
} PlayerState;

s32 func_L01_00653F88(s32 slot)
{
    PlayerState *player = (PlayerState *)D_003660F8[slot];
    s32 matches = 0;

    if (player != NULL) {
        PlayerAssociation *association = player->association;
        if (association != NULL) {
            AssociatedMoby *moby = association->moby;
            if (moby != NULL) {
                return moby->oclass == 0x20AE;
            }
        }
    }

    return matches;
}
