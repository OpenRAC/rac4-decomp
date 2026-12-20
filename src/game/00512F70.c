/* cflags: -fno-strength-reduce -fno-sched-interblock */
#include "common.h"

extern char *func_00453EB0(s16);
extern void func_004E1AE8(s32 a0);

/* For the nine slots at +0x2D30, release each one whose object matches its owner (default +0x2EF0). */
void func_00512F70(u8 *arg0) {
    s32 id;
    s32 *p;
    s32 i;
    s16 key;
    char *obj;

    p = (s32 *)(arg0 + 0x2D30);
    for (i = 0; i < 9; i++) {
        id = p[9];
        key = p[0];
        if (id == 0) {
            id = *(s32 *)(arg0 + 0x2EF0);
        }
        obj = func_00453EB0(key);
        if (obj != 0 && id == *(s32 *)(obj + 0x1C) && *(u8 *)(obj + 0x10) != 0) {
            func_004E1AE8(p[0]);
            *p++ = -1;
        } else p++;
    }
}
