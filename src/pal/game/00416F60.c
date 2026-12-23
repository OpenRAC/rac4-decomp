#include "pal/object_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad[3];
    s32 fC;
    u8 rest[0x30];
} DrawRecord;

s32 D_0021E4E0[2] = { (s32)0x80805040, 0x40007EFF };
s32 D_0021E4E8[2] = { 0x40803020, 0x20000080 };

extern void func_00416EC8(DrawRecord *entry, const s32 *first, const s32 *second);

/* Initialize the two draw records in the object's data block. */
void func_00416F60__pal(PalObject *object)
{
    func_00416EC8((DrawRecord *)((u8 *)object->data + 0x170),
                  D_0021E4E0, D_0021E4E8);
}
