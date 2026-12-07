/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u8 b[8]; } K8;
typedef struct { s32 a; s32 b; } Args;

extern K8 D_003CF870;
extern s32 func_00408050(s32 *);
extern s32 func_00408B18();
s32 func_003FD478(s32 *);
s32 func_003FD588(s32, s32 (*)(s32 *), s32);
s32 func_003FF720(s32 *);
s32 func_003FF7F0(s32, s32 (*)(), Args *);
s32 func_003FF4F8(s32, s32, void *, s32);
s32 func_003FF588(s32, s32, s32 *, u32, s32, s32, s32, s32);
s32 func_003FF668(s32, s32, s32 *, u32, s32, s32);
void func_003FD538(s32 *);
void func_003FF788(s32 *);

/* Creates two handles, checks the 0x80 sizes, runs the four-step setup and stores the summed lengths; any error gives -1. */
s32 func_00405B48(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, u32 t1, s32 *t2) {
    K8 k = D_003CF870;
    s32 s = 0;
    s32 h = 0;
    s32 r;
    Args A;
    s32 n1;
    s32 n2;

    while ((r = -1, a1 == 0x80) && t1 >= 0x80
           && (A.b = a3, A.a = a2, (r = func_003FD478(&s)) == 0)
           && (r = func_003FD588(s, func_00408050, 0)) == 0
           && (r = func_003FF720(&h)) == 0) {
        r = func_003FF7F0(h, func_00408B18, &A);
        if (r != 0) {
            break;
        }
        r = func_003FF4F8(s, h, &k, 0);
        if (r != 0) {
            break;
        }
        r = func_003FF588(s, t0, &n1, t1, a0, 0x80, 0, 0);
        if (r != 0) {
            break;
        }
        r = func_003FF668(s, t0 + n1, &n2, t1 - n1, 0, 0);
        if (r != 0) {
            break;
        }
        *t2 = n1 + n2;
        break;
    }
    if (r != 0) {
        r = -1;
    }
    func_003FD538(&s);
    func_003FF788(&h);
    return r;
}
