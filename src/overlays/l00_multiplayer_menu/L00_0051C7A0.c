/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004E09A0 (L39); names from relocations vs retail. */
#include "common.h"




typedef struct S2_004E09A0 { u8 pad[8]; s32 count; } S2_004E09A0;
typedef struct S_004E09A0 { s32 f0; S2_004E09A0 *p; } S_004E09A0;
extern void func_L00_00535898(void *);
extern void func_L00_004FAD28(void *);

void func_L00_0051C7A0(void *arg) {
    S_004E09A0 *a = arg;
    if (--a->p->count == 0) {
        func_L00_00535898(a->p);
    }
    func_L00_004FAD28(a);
}
