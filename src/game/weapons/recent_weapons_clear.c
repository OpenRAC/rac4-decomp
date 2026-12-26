/* C adapted from OpenRAC/rac4-decomp pull request #43 (SCES_532.85 reconstruction of the same routine) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern int recent_weapons[][3];
extern char quick_select[];
static inline unsigned int addr_add(unsigned int arg0, unsigned int arg1) { return arg0 + arg1; }
/* Empties the player's three recent weapons and flags the quick select for refresh. */
void recent_weapons_clear(int player) {
    int i;
    int *slots = recent_weapons[player];
    for (i = 2; i >= 0; i--) slots[i] = 0;
    *(int *)(addr_add((unsigned int)quick_select, 0x98) + player * 0xB8) |= 0xD;
}
