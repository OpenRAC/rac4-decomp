/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 pad0[0x94];
    void *f94;
    s32 f98;
    u8 pad9C[0x10];
    void *fAC;
    s32 fB0;
    u8 padB4[0x4];
    s32 fB8;
    s32 fBC;
    u8 padC0[0x8];
    void *fC8;
    u8 padCC[0x2C];
    void *fF8;
    void *fFC;
    u8 pad100[0x14];
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 f120;
} Type1;
typedef struct {
    s32 f0;
    u8 pad4[0x48];
    s32 f4C;
    u8 pad50[0x4];
    Type1 *f54;
} Type2;

extern void *func_0011A518(void *, s32, s32);
extern void func_L00_004FAD28(void *);
extern void func_L00_004FE578(void *);
extern void func_L00_00500C68(void *);

void func_L00_004FE448(Type2 *arg0) {
    void *f94 = arg0->f54->f94;
    void *fAC = arg0->f54->fAC;
    s32 f98 = arg0->f54->f98;
    s32 fB0 = arg0->f54->fB0;
    void *fF8 = arg0->f54->fF8;
    void *fFC = arg0->f54->fFC;

    if (arg0->f54->fC8 != 0) {
        func_L00_004FAD28(arg0->f54->fC8);
        arg0->f54->fC8 = 0;
    }
    func_L00_004FE578(arg0);
    func_0011A518(arg0->f54, 0, 0x198);
    arg0->f54->f98 = f98;
    arg0->f54->fB0 = fB0;
    arg0->f54->f94 = f94;
    arg0->f54->fAC = fAC;
    arg0->f54->fF8 = fF8;
    arg0->f54->fFC = fFC;
    if (arg0->f54->f94 != 0) {
        func_0011A518(arg0->f54->f94, 0, arg0->f54->f98);
    }
    func_L00_00500C68(arg0);
    arg0->f4C = 0;
    arg0->f54->f114 = 0;
    arg0->f54->f118 = 0;
    arg0->f54->f11C = 0;
    arg0->f54->f120 = 0;
    arg0->f0 = 0x300;
    arg0->f54->fB8 = 0;
    arg0->f54->fBC = 0;
}
