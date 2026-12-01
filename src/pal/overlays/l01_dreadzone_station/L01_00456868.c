#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Pvar {
    s32 x0;
    u8 pad4[0x38];
    u8 slot;
    u8 pad3D;
    u8 x3E;
    u8 pad3F[0x9];
    u8 *x48;
    s32 x4C;
    u8 pad50[0x18];
    s32 x68;
    s32 x6C;
} Pvar;

extern s32 D_00171250[];
extern s32 D_00171EF8[][10];
extern s32 D_00171E80[][10];
typedef struct Stats {
    u8 pad0[0x18];
    s32 a[3][4];
    s32 b[3][4];
} Stats;
extern Stats D_00171DB8;
extern void func_00490538(s32);
extern void func_00453E20(void *, s32, s32);

void func_L01_00456868(u8 *moby) {
    Pvar *pv;

    pv = *(Pvar **)(moby + 0xAC);
    *(s32 *)(pv->x48 + 0x2F00) = pv->x4C;
    D_00171250[*(s32 *)(pv->x48 + 0x2F10)] = pv->x3E;
    D_00171EF8[D_00171250[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x68 >> 31;
    D_00171DB8.b[D_00171250[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x68 >> 31;
    D_00171E80[D_00171250[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x6C >> 31;
    D_00171DB8.a[D_00171250[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x6C >> 31;
    func_00490538(*(s32 *)(pv->x48 + 0x2F00));
    func_00453E20((void *)(*(s32 *)(pv->x48 + 0x2F00) + 0x354), 0, 0x1C);
    func_00453E20((void *)(*(s32 *)(pv->x48 + 0x2F00) + 0x1E0), 0, 0x78);
    *(u128 *)(pv->x48 + 0x120) = 0;
    pv->x48[0x2ED3] = 0;
}
