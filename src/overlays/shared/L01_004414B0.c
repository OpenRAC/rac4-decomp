#include "common.h"

typedef struct Type1 Type1;

typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 fE;
    u8 fF;
} Type2;

struct Type1 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x49];
    u16 f6A;
    u8 pad6C[0x40];
    Type2 *fAC;
    u8 padB0[0x8];
    Type1 *fB8;
};

extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L00_005BCA18(void *);
extern void func_L00_005DD4A0(void *);
extern s32 func_L00_005E60D0(s32, s32);
extern void func_L01_00441AB0(void);

extern void *D_222A98;

/* Advances lifetime counter on object arg0, destroys it if expired/dead, else toggles flag and schedules draw callback. */
void func_L01_004414B0(Type1 *arg0)
{
    Type2 *ext;

    arg0->f6A++;
    ext = arg0->fAC;
    if (arg0 == 0 || arg0->f20 == 0xFE || arg0->f20 == 0xFD ||
        arg0->fB8 == 0 || arg0->fB8->f20 == 0xFE || arg0->fB8->f20 == 0xFD ||
        arg0->f6A >= ext->fC) {
        func_L00_005DD4A0(arg0);
        return;
    }
    if (func_L00_005BCA18(&ext->fF) != 0) {
        ext->fE ^= 1;
        ext->fF = func_L00_005E60D0(2, 4);
    }
    func_L00_005B0038(&D_222A98, func_L01_00441AB0, (s32)arg0);
}
