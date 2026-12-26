#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[844];
    s32 idx;
    s32 pad350;
    s32 arr[7];
} T_5C0F08;
typedef struct {
    u8 pad0[416];
    s32 f1A0;
    s32 pressed_buttons;
    s32 f1A8;
    u8 pad1AC[844 - 428];
    s32 k;
    s32 n;
    s32 a[7];
} PadButtonState;
extern T_5C0F08 main_pad;

/* PAL: from rac3-decomp's func_L39_005C2FD0 */
s32 pad_buttons_pressed_mp(PadButtonState *a0) {
    PadButtonState *p;
    if (a0 != 0) {
        p = a0;
    } else {
        p = &(*(PadButtonState *)&main_pad);
    }
    if (p->n >= 2) {
        return ~p->a[(p->k + 5) % 7] & p->a[(p->k + 6) % 7];
    }
    if (p->n == 1) {
        return ~p->f1A0 & p->a[(p->k + 6) % 7];
    }
    return p->pressed_buttons;
}
