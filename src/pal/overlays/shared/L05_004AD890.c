#include "pal/moby_class.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"

extern u8 *moby_array_short;
extern u8 *moby_array_scan_end_l05;
extern void *moby_pvar_header_word0c(void *);

/* Set the caller flag, then update configs for mobys outside class 0x268B. */
void func_L05_004AD890(u8 *arg0) {
    u8 *cur;
    void *cfg;

    arg0[0x30] = 0xFF;
    cur = moby_array_short;
    while (cur < moby_array_scan_end_l05) {
        if (((PalMobyClassView *)cur)->classId != 0x268B) {
            cfg = moby_pvar_header_word0c(cur);
            if (cfg != NULL) {
                *(f32 *)((u8 *)cfg + 0x38) = 48.0f;
                *(f32 *)((u8 *)cfg + 0x34) = 48.0f;
                *(s16 *)(cur + 0x32) = 0x80;
            }
        }
        cur += sizeof(PalMobyClassView);
    }
}
