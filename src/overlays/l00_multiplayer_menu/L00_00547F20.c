/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_L00_004FAAF0(void *, s32, s32, void *, s32);
extern void func_L00_00537FB0(void *);
extern void func_L00_00547500(void *);
extern void func_004FAD28(void *);
extern char D_004B0828[];

typedef struct {
    u8 pad0[0xC];
    void *f0C;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    u8 f30;
} Obj;

void func_L00_00547F20(Obj *arg0) {
    if (arg0 == 0) return;
    if (func_L00_004FAAF0(&arg0->f30, -1, 8, D_004B0828, 0x45) > 0) return;
    if (arg0->f0C != 0) func_L00_00537FB0(arg0->f0C);
    if (arg0->f10 != 0) func_L00_00537FB0(arg0->f10);
    if (arg0->f14 != 0) func_L00_00537FB0(arg0->f14);
    if (arg0->f18 != 0) func_L00_00537FB0(arg0->f18);
    if (arg0->f1C != 0) func_L00_00537FB0(arg0->f1C);
    if (arg0->f20 != 0) func_L00_00537FB0(arg0->f20);
    if (arg0->f24 != 0) func_L00_00537FB0(arg0->f24);
    if (arg0->f2C != 0) func_L00_00547500(arg0->f2C);
    func_004FAD28(arg0);
}
