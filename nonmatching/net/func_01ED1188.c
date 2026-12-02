/* Not matching yet: BYTES 57/404 (tools/try_func.py func_01ED1188 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;

struct Type2 {
    s32 count;              /* 0x00 */
    char pad04[0x4C];
    s32 f50;                /* 0x50 */
    s32 f54;                /* 0x54 */
    char pad58[8];
    s32 (*f60)();           /* 0x60 */
    s32 f64;                /* 0x64 */
    char pad68[8];
    s32 (*f70)();           /* 0x70 */
    s32 f74;                /* 0x74 */
    char pad78[0x14];
    u16 *f8C;               /* 0x8C */
    char pad90[4];
    s32 f94;                /* 0x94 */
    s32 f98;                /* 0x98 */
    char pad9C[4];
    s32 fA0;                /* 0xA0 */
    s32 fA4;                /* 0xA4 */
    s32 fA8;                /* 0xA8 */
    s32 fAC;                /* 0xAC */
    s32 *fB0;               /* 0xB0 */
};

extern Type2 *func_01ED2458(Type1 *arg0);
extern s32 func_01ED41E0(s32, s32, s32);
extern s32 D_00167F50[];

s32 func_01ED1188(Type1 *arg0) {
    Type2 *o;
    s32 ret;
    s32 i;
    s32 j;
    s32 t;
    s32 local[10];

    ret = 0x100;
    o = func_01ED2458(arg0);
    if (o == NULL) {
        return 0x1E;
    }
    for (i = 0; i < o->count; i++) {
        if (o->fB0 == NULL) {
            continue;
        }
        t = func_01ED41E0(o->fB0[i], o->f94, o->f98);
        for (j = 0; j < o->count; j++) {
            if (o->f8C[j] == i) {
                ret = j;
                break;
            }
        }
        if (t <= 0) {
            continue;
        }
        if (o->f60 != NULL) {
            ((void (*)())((s32 *)D_00167F50[0])[1])(o->f50, o->f54, o->fA0, o->fA4, o->fA8, o->f94);
            ((void (*)())((s32 *)D_00167F50[0])[6])(o->fA0, o->fA4, o->fA8, o->fAC);
            local[0] = ret;
            local[1] = o->fAC;
            local[2] = 0;
            local[3] = o->f64;
            ((void (*)())o->f60)(local);
        } else {
            if (o->f70 != NULL) {
                local[4] = ret;
                local[5] = o->f94;
                local[6] = t;
                local[7] = 0;
                local[8] = o->f74;
                ((void (*)())o->f70)(&local[4]);
            }
        }
    }
    return 0;
}
