/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F40C8. */
#include "pal/l00_hash_table.h"

typedef struct PalMenuSharedObject PalMenuSharedObject;

typedef struct {
    PalMenuSharedObject *first;
    void *second;
} PalMenuObjectPair;

extern void func_L00_00535D98(PalMenuSharedObject *);
extern void func_L00_00537430(s32);

void func_L00_00542940(PalMenuObjectPair *pair)
{
    if (pair != NULL) {
        func_L00_00535D98(pair->first);
        func_L00_00537430((s32)pair->second);
        func_L00_004FB228(pair);
    }
}
