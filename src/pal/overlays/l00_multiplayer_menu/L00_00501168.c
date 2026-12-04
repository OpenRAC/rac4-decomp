/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern PalConnectionRequest *func_L00_005172C0(PalConnectionRequest *request);
extern s32 func_L00_00516DB0(PalConnectionRequest *request);
extern s32 D_00499700[];

extern void *func_L00_005161D8(void);
extern PalConnectionRequest *func_L00_00516C68(void *table);
extern s32 func_L00_00517148(PalConnectionRequest *request, s32 command, s32 option, void *value);
extern s32 func_L00_00517128(PalConnectionRequest *request, s32 command, s32 option, s32 value);
extern PalConnectionRequest *func_L00_00517240(PalConnectionRequest *request, PalConnectionRequest *head);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

s32 func_L00_00501048(PalMenuConnection *connection, s32 attach)
{
    PalConnectionRequest *request;

    if (connection->f14 == NULL) {
        request = func_L00_00516C68(func_L00_005161D8());
        if (request == NULL) {
            return 0;
        }
        connection->f14 = request;
    } else {
        request = connection->f14;
        if (request == connection->f10) {
            connection->f10 = func_L00_005172C0(request);
        }
    }

    func_L00_00517148(request, 1, 0, NULL);
    if (func_L00_00517128(request, 0x75, 0x800, 1) == 0 &&
        func_L00_00517128(request, 0x75, 1, 0) == 0) {
        func_L00_004F89C8(0x14, 0xB8, 0x807, NULL, 0);
        return 0;
    }

    if (attach != 0) {
        if (connection->f10 != request) {
            connection->f10 = func_L00_00517240(request, connection->f10);
        }
    } else if (connection->f10 == request) {
        connection->f10 = func_L00_005172C0(request);
    }
    return 1;
}

void func_L00_00501168(PalMenuConnection *connection)
{
    PalConnectionRequest *request = connection->f14;
    if (request != NULL) {
        if (request == connection->f10) {
            PalConnectionRequest *next = func_L00_005172C0(request);
            if (next != NULL) {
                connection->f10 = next;
            }
        }
        func_L00_00516DB0(connection->f14);
        connection->f14 = NULL;
    }
}

s32 func_L00_005011E0(PalMenuConnection *connection)
{
    return connection->f30;
}

s32 func_L00_005011E8(PalMenuConnection *connection)
{
    return 1;
}

s32 func_L00_00501208(s64 flags)
{
    D_00499700[0] |= (s32)flags;
    return 1;
}

/* Marks the connection state and reports success. */
s32 func_L00_004FE230(PalMenuConnection *connection)
{
    connection->f2C = 3;
    return 1;
}

extern s32 func_L00_004FF9A8(PalMenuConnection *connection, s32 arg1);

s32 func_L00_004FFF60(PalMenuConnection *connection)
{
    if (!(func_L00_005011E0(connection) & 0x3000) ||
        (func_L00_005011E0(connection) & 0x4000)) {
        func_L00_004FF9A8(connection, 0);
    }
    return connection->methods->f10(connection);
}

s32 func_L00_00500060(PalMenuConnection *connection, void *buffer, s32 length)
{
    if (connection->f2C & 1) {
        connection->f18 = 1;
        func_L00_004F89C8(0x14, 0xD1, 0xCF, NULL, 0);
        return -1;
    }
    return connection->methods->f20(connection, buffer, length);
}

extern void func_L00_00517340(PalConnectionRequest *request);

/* Replace the pending requests, releasing the lists that the connection no longer uses. */
void func_L00_004FFEB8(PalMenuConnection *connection, PalConnectionRequest *first, PalConnectionRequest *second)
{
    PalConnectionRequest *head;
    if (connection->f14 != NULL && connection->f10 == connection->f14) {
        PalConnectionRequest *previous = connection->f10;
        connection->f10 = previous->next;
        previous->next = NULL;
    }
    head = connection->f0C;
    if (head != NULL && head != first) {
        func_L00_00517340(head);
    }
    head = connection->f10;
    if (head != NULL && head != second && connection->f0C != head) {
        func_L00_00517340(head);
    }
    connection->f0C = first;
    connection->f10 = second;
}
