#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_357D68[];
u8 weapon9_lob_moby_list_initialized = 0;

/* Empties the list of thrown mobys and sets its limits, once. */
void weapon9_lob_moby_list_init(void) {
    s32 *p;
    s32 i;
    s32 j;

    if (weapon9_lob_moby_list_initialized == 0) {
        D_357D68[138] = 5;
        D_357D68[137] = 0;
        D_357D68[136] = 0;
        p = D_357D68;
        for (i = 0x3F; i >= 0; i--) {
            p[0] = 0;
            p[64] = 0;
            p++;
        }
        for (j = 7; j >= 0; j--) {
            D_357D68[128 + j] = 0;
        }
        weapon9_lob_moby_list_initialized = 1;
    }
}
