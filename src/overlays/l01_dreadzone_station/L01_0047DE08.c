#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    f32 *f4;
    f32 *f8;
    s32 fC;
    f32 *f10;
    f32 *f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Info;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Info *fAC;
} Obj;

typedef struct { f32 *v; } PtrWord;
typedef struct { u32 v; } Word;
extern f32 D_00221A40[];
PtrWord D_00221A50 = {D_00221A40};
Word D_00221A54 = {0x7F804020};
Word D_00221A58 = {0x00804020};
f32 D_00221A60[2] = {1.0f, 0.0f};
f32 D_00221A68[2] = {6.0f, 0.0f};
f32 D_00221A70[2] = {4.0f, 0.0f};
extern s32 func_L01_00513E78();
extern s32 moby_pool_release(void *object);

/* Initialize the object's parameters on its first update. */
void func_L01_0047DE08(Obj *self) {
    Info *p = self->fAC;
    if (self->f20 == 0) {
        self->f20 = 1;
        p->f14 = D_00221A60;
        p->f10 = D_00221A68;
        p->fC = 1;
        p->f4 = D_00221A50.v;
        p->f18 = D_00221A54.v;
        p->f1C = D_00221A58.v;
        p->f8 = D_00221A70;
        p->f0 = 0;
        p->f20 = D_00221A54.v;
        moby_pool_release(self);
    }
    func_L01_00513E78(self);
}
