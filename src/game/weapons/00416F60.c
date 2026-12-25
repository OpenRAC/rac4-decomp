#include "vu0.h"

/* Partial object layout used by the object data accessors. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    u32 *data;
} PalObject;

s32 func_0047BBD8(PalObject *object);

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad[3];
    s32 fC;
    u8 rest[0x30];
} DrawRecord;

s32 D_0021E460[2] = { (s32)0x80805040, 0x40007EFF };
s32 D_0021E468[2] = { 0x40803020, 0x20000080 };

extern void func_00416EC8(DrawRecord *entry, const s32 *first, const s32 *second);

/* Initialize the two draw records in the object's data block. */
void func_00416F60(PalObject *object)
{
    func_00416EC8((DrawRecord *)((u8 *)object->data + 0x170),
                  D_0021E460, D_0021E468);
}
