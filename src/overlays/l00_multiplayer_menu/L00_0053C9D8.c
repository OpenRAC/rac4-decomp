/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_00500BC8 (L39); names from relocations vs retail. */
#include "common.h"


extern void func_L00_004FAD28(void *p);

typedef struct S_00500B50 { s32 a0, a4, a8, aC, a10; } S_00500B50;

typedef struct L_00500BC8 {
    void *f0;
    s32 count;
    void **names;
    void *values;
} L_00500BC8;
struct S_004DB110_00500EC8;
extern void func_L00_00516F68(struct S_004DB110_00500EC8 *);

void func_L00_0053C9D8(void *self) {
    L_00500BC8 *list = ((L_00500BC8 **)self)[3];
    s32 i;

    for (i = 0; i < list->count; i++) {
        if (list->names[i] != 0) {
            func_L00_004FAD28(list->names[i]);
        }
    }
    if (list->names != 0) {
        func_L00_004FAD28(list->names);
    }
    if (list->values != 0) {
        func_L00_004FAD28(list->values);
    }
    if (list->f0 != 0) {
        func_L00_00516F68(list->f0);
    }
    func_L00_004FAD28(list);
}
