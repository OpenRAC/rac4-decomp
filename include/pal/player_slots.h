#ifndef PAL_PLAYER_SLOTS_H
#define PAL_PLAYER_SLOTS_H

#include "common.h"

enum { PAL_PLAYER_SLOT_COUNT = 10 };

/* Loops search ten player slots. The backing storage also permits the
 * read-ahead of the next pointer in the final loop branch's delay slot. */
extern u8 *D_003367B8[]; /* Multiplayer Menu */
extern u8 *D_003660F8[]; /* Dreadzone Station */

#endif
