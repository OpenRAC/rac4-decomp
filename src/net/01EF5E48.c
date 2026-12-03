/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"

extern s32 func_0011AB04(u8 *);
extern s32 func_01EEC4E8(s32, s32, s32, f32);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019C9F0[];

typedef s32 (*Fn)(void *, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);

/* Calls a virtual method of the object's owner with the object's fields. */
void func_01EF5E48(char *a)
{
    s32 *s2 = **(s32 ***)(a + 0x80);
    u8 *s1;
    s32 s3;
    s32 a2, a3, t0;
    f32 fv;
    char *f;

    if (s2 == 0) {
        func_01F0C090(D_0019C9F0, 0xDC);
    }
    if (*(s32 *)a == 0 || (s32)a == -0xDC) {
        func_01F0C090(D_0019C9F0, 0xDD);
    }
    s1 = (u8 *)(a + 0xDC);
    s3 = func_0011AB04(s1);
    fv = *(f32 *)(a + 0xBC);
    if (0.0f < fv && *(s32 *)(a + 0xC4) != 0) {
        s3 = func_01EEC4E8((s32)s2, (s32)s1, *(s32 *)(a + 0xB4), fv);
    }
    f = *(char **)(a + 0xB0);
    f = *(char **)(f + 0x20);
    if (((s32 (*)(void *))f)(a) != 0) {
        a3 = *(s32 *)(a + 0xD0);
        a2 = *(s32 *)(a + 0xD4);
        t0 = *(s32 *)(a + 0xD8);
    } else {
        a3 = *(s32 *)(a + 0x30);
        a2 = *(s32 *)(a + 0x2C);
        t0 = *(s32 *)(a + 0xCC);
    }
    ((Fn)(*(s32 **)s2)[7])(s2, *(s32 *)(a + 4), a2, a3, t0,
                           *(f32 *)(a + 0x18), *(f32 *)(a + 0x1C), *(f32 *)(a + 0x20),
                           *(f32 *)(a + 0x24), *(f32 *)(a + 0x28),
                           *(s32 *)(a + 8), (s32)s1, s3,
                           *(s32 *)(a + 0xB4), *(s32 *)(a + 0xB8), *(s32 *)(a + 0xA0), *(s32 *)(a + 0xC4));
}
