/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
} PalMenuReadout;

typedef struct {
    s32 f0;
    u8 pad04[4];
    u64 f8;
    s32 f10;
} PalMenuReadoutOutput;

typedef struct {
    void *encodedValue;
    PalMenuReadout *value;
    u8 pad08[4];
    s32 f0C;
} PalMenuReadoutSlot;

typedef struct {
    u8 pad00[4];
    PalMenuReadoutSlot *slot;
} PalMenuReadoutOwner;

PalMenuReadout *func_L00_0052D9B0(PalMenuReadoutOwner *object)
{
    return object->slot->value;
}

s32 func_L00_00517598(PalMenuReadoutOwner *object, PalMenuReadoutOutput *out)
{
    s32 result = 0;
    PalMenuReadout *data = func_L00_0052D9B0(object);
    if (data != NULL && out != NULL) {
        out->f8 = data->f0;
        out->f10 = data->f8;
        out->f0 = data->f4;
        result = 1;
    }
    return result;
}

extern s64 func_L00_00535A38(void *encodedValue);

s32 func_L00_0052D9A0(PalMenuReadoutOwner *object)
{
    return object->slot->f0C;
}

s64 func_L00_0052DBF8(PalMenuReadoutOwner *object)
{
    return func_L00_00535A38(object->slot->encodedValue);
}
