#ifndef RAC4_PAL_MENU_TRANSFER_H
#define RAC4_PAL_MENU_TRANSFER_H

#include "pal/menu_record_validation.h"

typedef Node Request;
typedef struct PalRecordObject PalRecordObject;
typedef struct MenuTransferDescriptor MenuTransferDescriptor;
typedef struct MenuTransferTableEntry MenuTransferTableEntry;
typedef s32 (*MenuTransferInit)(const MenuTransferDescriptor **descriptor);

struct PalRecordObject {
    u8 pad00[0x14];
    u8 f14[0x14];
    const char *f28;
    PalRecordObject *f2C;
};

typedef struct {
    u8 bytes[8];
} MenuTransferKey;

typedef struct {
    const MenuTransferTableEntry *entries[3];
} MenuTransferTables;

u8 *func_003F6470(u8 *mask, u8 *key);
s32 func_003F6A40(const void *argument, const void *tables, u8 *left, s32 right, s32 *length, MenuTransferInit initialize, Request **out);
s32 func_003F6B90__pal(const void *argument, Request **out);
s32 func_003FD478(Request **out);
void func_003FD538(Request **out);
s32 func_003FD588(s32 object, s32 (*callback)(s32 *), s32 argument);
s32 func_003FF4F8(Request *request, PalRecordObject *other, const void *descriptor, s32 flags);
s32 func_003FF720(PalRecordObject **object);
void func_003FF788(PalRecordObject **object);
s32 func_003FF7F0__pal(PalRecordObject *object, MenuTransferInit initialize, const void *argument);
s32 func_003FF868__pal(PalRecordObject *object);
s32 func_00408998(void *object, void *kind, s32 a, s32 b, const MenuTransferTableEntry *const *list);

s32 func_003F7090__pal(Request *request, void *buffer, u32 position, u32 count);
s32 func_003F7118(Request *request);

s32 func_L00_0050D6F8(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0050DE30(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0055AC70(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0050D760(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0050DE98(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0055ACD8(Request *request, void *buffer, u32 position, u32 count);

#endif
