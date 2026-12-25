#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Type3 Type3;
typedef struct {
    char pad0[0x4C];
    s32 (*f4C)(Type3 *);
} Type4;
struct Type3 {
    char pad0[0x14];
    Type4 *f14;
};
typedef struct {
    char pad0[0x40];
    Type3 *f40;
} Type2;
typedef struct {
    char pad0[0xAC];
    Type2 *fAC;
} Type1;

extern s32 current_view;
extern void func_0046D258(Type1 *, s32, void *);
extern void func_L00_00513A00(Type1 *, void *, s32, f32, f32, f32, f32);

/* When the object's handler reports the expected value, fetches a position and plays effect 0x76 there. */
void func_L01_00412298(Type1 *a0) {
    char buf[16];
    Type3 *p = a0->fAC->f40;

    if (p->f14->f4C(p) == current_view) {
        func_0046D258(a0, 0, buf);
        func_L00_00513A00(a0, buf, 0x76, 1.0f, 0.0f, 0.0f, 0.9f);
    }
}
