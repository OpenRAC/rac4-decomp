/* Not matching yet: SIZE ours 352 / retail 348 (tools/try_func.py func_01E9AB50 --diff). Not part of the build. */
/* cflags: @ee296 -O3 -G0 */
#include "common.h"

typedef struct { s32 lo; s32 hi; s32 f8; s32 fC; } R_10;
typedef struct { s32 pad[10]; s32 f28; s32 f2C; s32 f30; } S2;
typedef struct { s32 f0; s32 f4; } S1;

extern void func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern R_10 *func_01E9AAC8(s32 key, R_10 *r);
extern R_10 *D_00165F80;
extern R_10 *D_00165F84;
extern R_10 *D_00165F88;

void func_01E9AB50(void *arg0, void *arg1, S2 *arg2, S1 *arg3) {
    R_10 *r;
    s32 a0;
    s32 v0;

    r = NULL;
    a0 = 0;
    if (arg0 != NULL && arg1 != NULL) {
        switch (arg2->f28) {
        case 3:
            a0 = a0;
        case 4:
            v0 = arg3->f0;
            a0 = v0;
            if (v0 == 0x12E) {
                a0 = arg3->f4;
            }
            break;
        case 2:
            a0 = arg3->f0;
            break;
        }
        if (a0 != 0) {
            v0 = arg2->f30;
            if (v0 > 0) {
                if (v0 < 4) {
                    r = func_01E9AAC8(a0, D_00165F84);
                }
            }
        }
        a0 = arg2->f2C;
        if (a0 != 0) {
            r = func_01E9AAC8(a0, D_00165F80);
        }
        if (r == NULL) {
            r = func_01E9AAC8(arg2->f30, D_00165F88);
        }
        func_0011A518(arg0, 0, (s32)arg1);
        if (r != NULL) {
            if (r->fC != 0) {
                ((void (*)(void *, void *, s32, S2 *, S1 *))r->fC)(arg0, arg1, r->f8, arg2, arg3);
            } else {
                func_0011AFC8(arg0, (char *)r->f8, (s32)arg1);
            }
        }
    }
}
