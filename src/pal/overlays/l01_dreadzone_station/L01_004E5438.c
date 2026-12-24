/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_L01_004E3498: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"

extern void func_L00_0062C7A0(s32, s32, s32);
extern void func_0046C6B0(void *);
extern void func_0046D258(void *, s32, void *);
extern void func_004732B8(void *);
extern s32 func_L01_00401A30(u8 *, vu0_q, vu0_q, s32, s32, f32);
extern s32 func_L01_0056CDB0(u8 *);
extern void func_L01_0056E7F8(void *);
extern s32 func_L01_00588B08(void *);
extern void func_L01_00591BD8(u8 *, s32, s32);
extern void func_L01_005A8928(u8 *);
extern vu0_q D_L01_002302C0[];

typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} Type1;

extern Type1 D_L01_00230380[];

/* Process the object, update effect settings and enter state 24. */
void func_L01_004E5438(u8 *a0, s32 a1) {
    u8 *fAC = *(u8 **)(a0 + 0xAC);
    vu0_q f00, f10;
    func_L01_0056CDB0(a0);
    func_L01_0056E7F8(a0);
    func_L01_005A8928(a0);
    func_0046D258(a0, 0, &f00);
    func_L00_0062C7A0(0, 0x400, 0);
    __asm__("vsub.xyz %0, %1, %2"
            : "=j"(f10) : "0"(D_L01_002302C0[0]), "j"(f00));
    func_L01_00401A30(a0, f00, f10, 1, 1, 5.0f);
    D_L01_00230380[0].f40 = 0.05f;
    D_L01_00230380[0].f48 = 25;
    D_L01_00230380[0].f20 = 0.1f;
    D_L01_00230380[0].f28 = 17;
    D_L01_00230380[0].f2C = 0;
    func_004732B8(a0);
    if (*(void **)(fAC + 0x488) != 0) {
        func_0046C6B0(*(void **)(fAC + 0x488));
        *(void **)(fAC + 0x488) = 0;
    }
    func_L01_00591BD8(a0, 24, 2);
    if (fAC[0x458] == 0)
        func_L01_00588B08(a0);
    else if (a1 == 0)
        func_0046C6B0(a0);
}
