/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x10];
    void *data;
    u8 pad14[0x10];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad00[0x22];
    u8 classIndex;
    u8 pad23;
    MobyClass *resource;
    u8 pad28[0x2E];
    u8 field56;
    u8 pad57[0x19];
    f32 scale;
    u8 pad74[0x24];
    void *data;
    u8 pad9C[0x20];
    s16 classId;
} ClassObject;

extern u8 D_00267F50[];
extern MobyClass *D_00267400[];
extern void moby_set_anim_frame(void *, s32, f32);
extern void func_L00_00507EA8(u8 *);

/* Change object class while preserving scale relative to the class default. */
void func_L07_0053F738(ClassObject *object, s32 id)
{
    MobyClass *resource;
    f32 scale;

    if (id == -1)
        return;

    moby_set_anim_frame(object, 0, 0.0f);
    scale = object->scale / object->resource->scale;
    object->classId = (s16)id;
    object->scale = scale;
    object->classIndex = D_00267F50[object->classId];
    resource = D_00267400[object->classIndex];
    object->resource = resource;
    scale *= resource->scale;
    object->field56 = 0xFF;
    object->scale = scale;
    object->data = resource->data;
    moby_set_anim_frame(object, 0, 0.0f);
    func_L00_00507EA8((u8 *)object);
}
