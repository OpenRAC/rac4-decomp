/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"

typedef struct PalMenuHandleObject PalMenuHandleObject;
typedef struct {
    u8 pad00[0x14];
    s32 (*f14)(PalMenuHandleObject *object);
} PalMenuHandleOps;

struct PalMenuHandleObject {
    PalMenuHandleOps *methods;
    u8 pad04[0x4C];
    s32 f50;
    u8 pad54[4];
};

extern void func_L00_00539298(PalMenuHandleObject *object);

s32 func_L00_00539040(PalMenuHandleObject *object)
{
    return object->methods->f14(object);
}

PalMenuHandleObject *func_L00_00539250(void)
{
    PalMenuHandleObject *object = func_L00_004FB1D8(sizeof(*object));

    if (object == NULL) {
        return NULL;
    }
    func_L00_00539298(object);
    object->f50 = 1;
    return object;
}
