#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"
extern void *mp_session;

typedef struct Type1 {
    u8 pad00[0x124];
    f32 f124[20];
    s32 f174[10];
} Type1;

extern Type1 *match_setup;

extern s32 func_L00_0077AB20(s32 arg0);
extern s32 func_L00_00772630(s32 arg0, s32 id, s32 which, void *buf);

/* For each slot i < 10 accepted by func_L00_0077AB20: out[i] = (s32)f124[i] of `match_setup` when it is set, else word `column` of the func_L00_00772630 block for key f174[i] (read through the null pointer, as retail does). */
void func_L00_0077AF20(s32 column, s32 *out)
{
    s32 service = *(s32 *)((u8 *)mp_session + 0x50);
    s32 stats[100];
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_L00_0077AB20(i) != 0) {
            Type1 *roster = match_setup;

            if (roster != 0) {
                out[i] = roster->f124[i];
            } else if (func_L00_00772630(service, roster->f174[i], 0, stats)) {
                out[i] = stats[column];
            }
        }
    }
}
