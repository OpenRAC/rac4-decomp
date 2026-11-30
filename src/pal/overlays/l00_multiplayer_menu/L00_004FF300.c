/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_entry_array.h"
#include "pal/l00_hash_table.h"
#include "pal/menu_connection.h"

struct PalMenuConnectionState {
    u8 pad00[0x8C];
    void *f8C;
    u8 pad90[0x14];
    void *fA4;
    u8 padA8[0x6C];
    s32 f114;
    u32 f118;
    u32 f11C;
    s32 f120;
    u8 pad124[0x3C];
    void *f160;
    u8 pad164[0x18];
    MenuEntryArray *f17C;
    u8 pad180[0x18];
};

extern s32 *func_0011A1A0(void);
extern s32 func_L00_00505978(PalMenuConnection *connection, s32 command, void *buffer, s32 count);
extern s64 func_L00_0051A3F0(void);
extern s32 func_L00_004FF4D8(PalMenuConnection *connection);

s32 func_L00_004FF300(PalMenuConnection *connection, void *buffer, s32 count)
{
    s32 result;

    *func_0011A1A0() = 0;
    if (connection->state->f114 != 0) {
        func_L00_004FF4D8(connection);
    }
    connection->state->f120 = 1;
    result = func_L00_00505978(connection, 0x17, buffer, count);
    if (result == -1 && connection->state->f120 == 0) {
        func_L00_0051A3F0();
        connection->state->f120 = 0;
        connection->f1C++;
        result = func_L00_00505978(connection, 0x17, buffer, count);
        connection->f1C--;
    } else {
        connection->state->f120 = 0;
    }
    return result;
}

s32 func_L00_004FF4D8(PalMenuConnection *connection)
{
    PalMenuConnectionState *state = connection->state;
    s32 result = 0;
    if (state->f114 && state->f8C == NULL && state->fA4 == NULL &&
        (func_L00_005011E0(connection) & 0x3000) == 0) {
        connection->f30 = 0x3004;
        result = 1;
        connection->state->f114 = 0;
        connection->state->f11C++;
        connection->state->f118++;
    }
    return result;
}

extern void func_L00_00528288(PalMenuConnection *connection);
extern void func_L00_00519550(void *object);
extern void func_L00_00508810(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_004F8128(void *object);

void func_L00_004FEA78(PalMenuConnection *connection)
{
    func_L00_00528288(connection);
    if (connection->state->f160 != NULL) {
        func_L00_00519550(connection->state->f160);
        connection->state->f160 = NULL;
    }
    if (connection->state->f17C != NULL) {
        func_L00_00508810(connection->state->f17C, func_L00_004F8128);
        connection->state->f17C = NULL;
    }
}

typedef struct {
    u8 pad00[0x20];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    void *f30;
    u8 pad34[0x0C];
    void *entries[10];
    MenuEntryArray *f68;
    s32 f6C;
} MenuResources;

extern s32 func_L00_004FAFF0(s32 *handle, s32 value, s32 group, const char *file, s32 line);
extern void func_L00_00526710(void *resource);
extern void func_L00_004F7EA0(void *resource);
extern void func_L00_004F8720(void *resource);
extern const char D_L00_004AC9C0[];

void func_L00_004FF798(MenuResources *obj)
{
    void **first;
    void **second;
    s32 index;

    if (func_L00_004FAFF0(&obj->f6C, -1, 0xD, D_L00_004AC9C0, 0x4F) > 0) {
        return;
    }
    if (obj->f20 != NULL) {
        func_L00_00526710(obj->f20);
    }
    if (obj->f24 != NULL) {
        func_L00_00526710(obj->f24);
    }
    if (obj->f28 != NULL) {
        func_L00_00526710(obj->f28);
    }
    if (obj->f2C != NULL) {
        func_L00_00519550(obj->f2C);
    }
    if (obj->f30 != NULL) {
        func_L00_00519550(obj->f30);
    }

    second = &obj->entries[1];
    first = &obj->entries[0];
    for (index = 4; index >= 0; index--) {
        if (*first != NULL) {
            func_L00_004F7EA0(*first);
        }
        if (*second != NULL) {
            func_L00_004F8720(*second);
        }
        second += 2;
        first += 2;
    }

    if (obj->f68 != NULL) {
        func_L00_00508810(obj->f68, func_L00_004F7EA0);
    }
    func_L00_004FB228(obj);
}
