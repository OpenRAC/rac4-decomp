/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_00505DD0 (L39); names from relocations vs retail. */
#include "common.h"


extern void func_L00_004FAD28(void *);

typedef struct S_00505D50 S_00505D50;

typedef struct {
    s32 f0;
    s32 (*init)(S_00505D50 *);
} T_00505D50;

struct S_00505D50 {
    s32 f0;
    s32 f4;
    T_00505D50 *type;
    s32 fC;
    s32 f10;
};

typedef struct S_00505DD0 S_00505DD0;
typedef struct {
    s32 f0;
    s32 (*init)(S_00505DD0 *);
    void (*free)(S_00505DD0 *);
} T_00505DD0;
struct S_00505DD0 {
    s32 f0;
    s32 f4;
    T_00505DD0 *type;
};

void func_L00_00541BE0(S_00505DD0 *o) {
    if (o == 0) {
        return;
    }
    if (o->type != 0 && o->type->free != 0) {
        o->type->free(o);
    }
    func_L00_004FAD28(o);
}
