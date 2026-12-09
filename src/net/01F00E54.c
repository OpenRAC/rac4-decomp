/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern void func_01EE68FC(void *, s8 *, s32);
extern s32 func_01EEE39C(void);
extern void func_01F02B38(void *, void *);
extern s8 D_0019DE58[];
extern s8 D_0019DE60[];

typedef struct {
    char pad0[0xD0];
    void *arr;
    char pad1[0xE8 - 0xD4];
    s32 idx;
} Obj0;

typedef struct {
    char pad0[0x5B10];
    s32 f5B10;
} Obj1;

typedef struct {
    char pad0[4];
    s8 *f4;
    char pad1[8];
    s32 f10;
} Ent;

typedef struct {
    char pad0[4];
    s8 *f4;
} Arr;

typedef struct {
    char pad0[0xC];
    void (*fC)(void *, s32, s8 *);
} Vtbl;

typedef struct {
    Vtbl *vt;
} Base;

void func_01F00E54(Obj0 *a0, Obj1 *a1)
{
    void *local;

    if (a1->f5B10 == 0) {
        func_01F02B38(a0, &local);
        if (local != 0) {
            if (((Ent *)local)->f4 != 0) {
                if (func_0011A8A0(((Ent *)local)->f4, D_0019DE58) != 0) {
                    Base *t = (Base *)func_01EEE39C();
                    void *vt = t->vt;
                    vt = *(void **)((char *)vt + 0xC);
                    ((void (*)(void *, s32, s8 *))vt)(t, 1, D_0019DE60);
                    func_01EE68FC(a1, ((Ent *)local)->f4, ((Ent *)local)->f10);
                }
            }
        } else {
            Arr *base = (Arr *)((a0->idx << 5) + (s32)a0->arr);
            if (base->f4 != 0) {
                if (func_0011A8A0(base->f4, D_0019DE58) != 0) {
                    Base *t = (Base *)func_01EEE39C();
                    void *vt = t->vt;
                    vt = *(void **)((char *)vt + 0xC);
                    ((void (*)(void *, s32, s8 *))vt)(t, 1, D_0019DE60);
                    func_01EE68FC(a1, ((Arr *)((a0->idx << 5) + (s32)a0->arr))->f4, 0);
                }
            }
        }
    }
}
