/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "pal/menu_packet.h"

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

struct MenuResources {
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
};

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

extern void func_L00_004F89C8(s32 group, s32 code, s32 reason, const char *file, s32 line);
extern s32 func_L00_004FF9A8(PalMenuConnection *connection, s32 mode);
extern void *func_L00_00508260(void);
extern void *func_0011A518(void *dest, s32 value, u32 size);
extern void *func_L00_0051AC40(void);
extern void func_L00_0051ACB8(void *object);
extern const char D_L00_004AC9D8[];

PalMenuConnection *func_L00_004FFAE0(PalMenuPacketContext *packet)
{
    PalMenuPacketRegistry *registry = func_L00_00508260();
    MenuEntryArray *entries = registry->f0;
    PalMenuConnection *connection;

    if (packet == NULL) {
        func_L00_004F89C8(0x14, 0xBA, 0xC3, NULL, 0);
        return NULL;
    }
    if (packet->methods == NULL) {
        func_L00_004F89C8(0x14, 0xBA, 0xE4, NULL, 0);
        return NULL;
    }
    connection = func_L00_004FB1D8(sizeof(*connection));
    if (connection == NULL) {
        goto allocation_failed;
    }

    func_0011A518(connection, 0, sizeof(*connection));
    if (packet->fA0 != NULL) {
        func_L00_004FAFF0(&packet->fA0->f6C, 1, 0xD, D_L00_004AC9D8, 0x121);
        connection->f84 = packet->fA0;
    } else {
        connection->f84 = NULL;
    }
    connection->f8C = packet->fB4;
    connection->f90 = packet->fB8;
    connection->fB4 = packet->fAC;
    connection->fB8 = packet->fA8;
    connection->fBC = packet->fB0;
    func_L00_004FAFF0(&packet->f78, 1, 0xC, D_L00_004AC9D8, 0x12C);
    connection->fDC = packet;
    connection->fE8 = 0;
    connection->methods = packet->methods;
    if ((connection->f128 = func_L00_0051AC40()) == NULL) {
        goto clean_connection;
    }
    if (connection->methods->f04(connection) != 0) {
        goto initialized;
    }

clean_connection:
    if (connection->f128 != NULL) {
        func_L00_0051ACB8(connection->f128);
    }
    func_L00_005009A8(packet);
    func_L00_004FB228(connection);
    goto allocation_failed;

initialized:
    connection->fFC = 1;
    connection->f24 = packet->methods->f10 != func_L00_00500EF8;
    connection->f100 = packet->f08;
    connection->f114 = connection->fDC->f118;
    connection->f110 = connection->fDC->f114;
    connection->f88 = 0;
    func_L00_004FF9A8(connection, 1);
    func_L00_0051B248(entries, connection, &connection->fF0);
    return connection;

allocation_failed:
    func_L00_004F89C8(0x14, 0xBA, 0x21, NULL, 0);
    return NULL;
}

extern s32 func_L00_005080C0(PalMenuConnection *connection);
extern void func_L00_00507E38(PalMenuSession *session);
extern void func_L00_00517468(void *object);
extern void func_L00_00500FA8(PalMenuConnection *connection);
extern s32 func_L00_00500C08(PalMenuConnection *connection, PalMenuConnectionMethods *methods);
extern s32 func_L00_004FFF60(PalMenuConnection *connection);

/* Initialize the connection and restart the appropriate request path. */
s32 func_L00_004FF9A8(PalMenuConnection *connection, s32 mode)
{
    s32 state;
    s32 type;

    if (connection->methods == NULL) {
        func_L00_004F89C8(0x14, 0xA5, 0xBC, NULL, 0);
        return 0;
    }
    if (func_L00_005080C0(connection) != 0) {
        func_L00_00507E38(connection->fB0);
        connection->fB0 = NULL;
    }
    state = connection->f24 ? 0x6000 : 0x5000;
    connection->fD4 = 0;
    connection->f30 = state;
    connection->f5C = 0;
    connection->f2C = 0;
    connection->f04 = 0;
    type = connection->methods->type;
    connection->f18 = 1;
    connection->type = type;
    connection->f10C = type;
    connection->f38 = 0xF0;
    connection->f58 = connection->fDC->fA4;
    if (connection->pendingBuffer != NULL) {
        func_L00_00517468(connection->pendingBuffer);
        connection->pendingBuffer = NULL;
    }
    func_L00_00500FA8(connection);
    connection->f108 = 0;
    if (mode == 0 && (connection->fB0 == NULL || connection->f20 == func_L00_004FFF60)) {
        if (!func_L00_00500C08(connection, connection->fDC->methods)) {
            return 0;
        }
    } else {
        connection->methods->f08(connection);
    }
    return 1;
}
