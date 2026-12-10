#include "common.h"

typedef struct {
    u8 pad00[0x1D7];
    u8 firstFlag;
    u8 pad1D8[5];
    u8 secondFlag;
} LevelObjectContext;

typedef struct {
    u8 pad00[0xAC];
    LevelObjectContext *context;
} LevelObject;

extern s32 D_0021E714;

s32 func_L05_00466398(LevelObject *object)
{
    LevelObjectContext *context;
    if (D_0021E714 == 1) {
        return 1;
    }
    context = object->context;
    if (context->firstFlag != 0) {
        return 0;
    }
    if (context->secondFlag != 0) {
        return 0;
    }
    return 1;
}
