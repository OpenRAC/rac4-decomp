/* Not matching yet: BYTES 12/292 (tools/try_func.py func_0013C2E8 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_0012A718();
extern s32 func_0012D420();
extern s32 func_0012D470();
extern s32 D_00167C20;
extern u8 D_001AEFC0[];
extern s32 D_001AF280;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0x80 - 8];
} Type1;
extern Type1 D_001AF200;

s32 func_0013C2E8(s32 arg0) {
    s32 old = D_00167C20;
    Type1 *p;
    s32 r;
    if (arg0 == 0) {
        p = &D_001AF200;
        p->f0 = 0x18;
        D_00167C20 = 0;
        p->f4 = 0;
        while (func_0012A718(D_001AEFC0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0)
            ;
    } else {
        if (old == 0) {
            p = &D_001AF200;
            p->f0 = 0x18;
            p->f4 = 1;
            while (func_0012A718(D_001AEFC0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0)
                ;
        }
        r = func_0012D420();
        D_001AF280 = old;
        D_00167C20 = arg0;
        if (r == 1)
            func_0012D470();
    }
    return old;
}
