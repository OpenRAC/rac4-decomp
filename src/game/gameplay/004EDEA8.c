/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
extern void *weapon_def_get(int, int);
/* Picks the value of the halfword at +0x74 of a moby from the item id and whether the third
   argument is 9; item 9 also checks the moby's class. */
void func_004EDEA8(int moby, int item_id, int level)
{
    void *item = weapon_def_get(item_id, 0);
switch (item_id) {
    case 2: if (level == 9) *(short *)(moby + 116) = 1; else *(short *)(moby + 116) = 0; break;
    case 3: if (level == 9) *(short *)(moby + 116) = 49; else *(short *)(moby + 116) = 3; break;
    case 6: if (level == 9) *(short *)(moby + 116) = 15; else *(short *)(moby + 116) = 0; break;
    case 7: if (level == 9) *(short *)(moby + 116) = 7; else *(short *)(moby + 116) = 0; break;
    case 4: if (level == 9) *(short *)(moby + 116) = 12; else *(short *)(moby + 116) = 3; break;
    case 8: if (level == 9) *(short *)(moby + 116) = 15; else *(short *)(moby + 116) = 1; break;
    case 5: if (level == 9) *(short *)(moby + 116) = 6; else *(short *)(moby + 116) = 1; break;
    case 15: if (level == 9) *(short *)(moby + 116) = 31; else *(short *)(moby + 116) = 3; break;
    case 9:
        if (*(short *)(moby + 188) == 9458) {
            if (level == 9) *(short *)(moby + 116) = 3; else *(short *)(moby + 116) = 0;
        } else if (*(short *)(moby + 188) == *(short *)((char *)item + 60)) {
            if (level == 9) *(short *)(moby + 116) = 7; else *(short *)(moby + 116) = 6;
        }
        break;
    }
}
