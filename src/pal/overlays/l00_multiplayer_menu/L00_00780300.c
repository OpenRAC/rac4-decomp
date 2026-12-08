#include "common.h"
#include "pal/global_002234A4.h"

typedef struct Type1 {
    u8 pad00[0x124];
    f32 f124[20];
    s32 f174[10];
} Type1;

extern Type1 *D_L00_0021E070;

extern s32 func_L00_0077AB20(s32 arg0);
extern s32 func_L00_00777640(s32 arg0, s32 id, s32 which, void *buf);

/* For each slot i < 10 accepted by func_L00_0077AB20: out[i] = (s32)f124[i] of D_L00_0021E070 when it is set, else word `column` of the func_L00_00777640 block for key f174[i] (read through the null pointer, as retail does). */
void func_L00_00780300(s32 column, s32 *out)
{
    s32 service = *(s32 *)((u8 *)D_002234A4 + 0x50);
    s32 stats[100];
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_L00_0077AB20(i) != 0) {
            Type1 *roster = D_L00_0021E070;

            if (roster != 0) {
                out[i] = roster->f124[i];
            } else if (func_L00_00777640(service, roster->f174[i], 0, stats)) {
                out[i] = stats[column];
            }
        }
    }
}
