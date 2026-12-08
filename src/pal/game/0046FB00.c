/* cflags: @divpad */
#include "common.h"

typedef struct Type2 Type2;
struct Type2 {
    char pad0[0x10];
    Type2 *f10;
    char pad14[4];
    f32 f18;
    f32 f1C;
};

typedef struct Type1 {
    char pad0[0x50];
    Type2 *f50;
} Type1;

extern void func_0046F068(u8 *entry);

/* With a positive count, stores 1/count at +0x1C, subtracts it from +0x18 and returns while +0x18 stays above
   zero; otherwise unlinks the entry from the owner's list at +0x50 (chained through +0x10) and frees it. */
void func_0046FB00(Type1 *arg0, Type2 *arg1, s32 arg2) {
    Type2 **p;
    Type2 *cur;

    if (arg2 > 0) {
        arg1->f1C = 1.0f / arg2;
        arg1->f18 -= arg1->f1C;
        if (!(arg1->f18 <= 0.0f)) {
            return;
        }
    }
    p = &arg0->f50;
    while (1) {
        cur = *p;
        if (cur == NULL) {
            break;
        }
        if (cur == arg1) {
            *p = arg1->f10;
            func_0046F068((u8 *)arg1);
            break;
        }
        p = &cur->f10;
    }
}
