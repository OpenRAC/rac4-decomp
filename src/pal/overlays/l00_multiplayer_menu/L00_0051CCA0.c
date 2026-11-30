/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"

typedef struct {
    u8 pad00[8];
    s32 references;
} PalMenuSharedObject;

typedef struct {
    u8 pad00[4];
    PalMenuSharedObject *shared;
} PalMenuObject;

typedef struct {
    s32 type;
    u8 pad04[8];
    void *data;
} PalMenuTypedResource;

typedef struct {
    u8 pad00[0xC];
    void *f0C;
    void *f10;
    void *f14;
} PalMenuResourceData;

extern void func_L00_00535D98(PalMenuSharedObject *shared);
extern void func_L00_00526710(void *data);
extern void func_L00_00519D88(void *data);
extern void func_L00_00519550(void *data);
extern void *func_0011A518(void *buffer, s32 value, u32 size);

void func_L00_0051CCA0(PalMenuObject *object)
{
    if (--object->shared->references == 0) {
        func_L00_00535D98(object->shared);
    }
    func_L00_004FB228(object);
}

s32 func_L00_0051D360(PalMenuTypedResource *resource)
{
    if (resource->type == 0x74) {
        PalMenuResourceData *data = resource->data;
        if (data->f0C == NULL || data->f10 == NULL || data->f14 == NULL) {
            return 1;
        }
    }
    return 0;
}

void func_L00_0051D568(PalMenuTypedResource *resource)
{
    switch (resource->type) {
    case 6:
    case 0x13:
        func_L00_00526710(resource->data);
        break;
    case 0x42:
    case 0x46:
    case 0x71:
    case 0x74:
        func_L00_00519D88(resource->data);
        break;
    case 0x1C:
        func_L00_00519550(resource->data);
        break;
    }
}

void func_L00_00520868(void *state)
{
    func_0011A518(state, 0, 0x18);
}
