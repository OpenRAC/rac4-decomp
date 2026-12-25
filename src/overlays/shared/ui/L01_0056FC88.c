#include "common.h"

extern void func_L00_005C9D50(void);
extern s32 func_L00_00696108(s32 *, s32, s32, s32);
extern s32 D_2239D0;
extern s32 D_24AD28[];
extern s16 D_24AD48[];

/* Cancels a message by id: stops it first if it is the current one and `stop` is set, then marks
   every queued copy unused. */
void func_L01_0056FC88(s16 message_id, s32 stop) {
    s32 i;
    if (D_24AD28[0] == message_id) {
        if (stop != 0) {
            func_L00_005C9D50();
        }
    }
    for (i = 0; i < D_24AD48[2]; ) {
        s32 n;
        s16 *p;
        s32 next = i + 1;

        n = func_L00_00696108(&D_2239D0, D_24AD48[0] + next, 0, 15);
        p = (s16 *)((u8 *)D_24AD48 + n * 24);
        if (p[4] == message_id) {
            p[4] = -1;
        }
        i = next;
    }
}
