/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} A;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    A *fC;
} B;
extern void func_00403308(void *, s32, s32);
extern void *func_0040B5B8(void *, s32, B *, s32);
extern void func_0040B410(void *);
extern s32 D_003CD230[];

/* Sends an update to the key store (func_0040B5B8 with D_003CD230) built from the two words of
 * arg3 and the given values.
 * Parameters: arg0 the target, arg1 and arg2 the values, arg3 a two-word key. */
void func_00408FB8(s32 target, s32 value_a, s32 value_b, A *key) {
    A a;
    B b;

    func_00403308(&b, 0, sizeof(b));
    b.f4 = value_a;
    b.f8 = value_b;
    a.f0 = key->f0;
    a.f4 = key->f4;
    a.f8 = 0;
    b.fC = &a;
    func_0040B410(func_0040B5B8(D_003CD230, 0, &b, target));
}
