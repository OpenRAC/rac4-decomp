/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern s32 *func_0011A1A0(void);
extern void func_L00_004F89C8(s32 group, s32 code, s32 reason, const char *file, s32 line);
extern s32 func_L00_00500020(PalMenuConnection *connection, void *buffer, s32 count);

static inline s32 transferStream(PalMenuConnection *connection, void *buffer, s32 count, s32 writing)
{
    s32 result;
    s32 errorCode = writing ? 0x79 : 0x78;
    s32 (*probe)(PalMenuConnection *);

    *func_0011A1A0() = 0;
    if ((func_L00_005011E0(connection) & 0x3000) == 0) {
        goto blocked;
    }
    if (connection->f1C != 0) {
        goto blocked;
    }
    probe = connection->f20;
    if (probe == NULL) {
        func_L00_004F89C8(0x14, errorCode, 0x44D, NULL, 0);
        return -1;
    }
    result = probe(connection);
    if (result < 0) {
        return result;
    }
    if (result == 0) {
        func_L00_004F89C8(0x14, errorCode, 0xE5, NULL, 0);
        return -1;
    }
    if (writing) {
        return func_L00_00500060(connection, buffer, count);
    }
    return func_L00_00500020(connection, buffer, count);
blocked:
    func_L00_00500EF8(connection);
    return -1;
}

s32 func_L00_004FBF60(PalMenuConnection *connection, void *buffer, s32 count)
{
    return transferStream(connection, buffer, count, 0);
}

s32 func_L00_004FC040(PalMenuConnection *connection, void *buffer, s32 count)
{
    return transferStream(connection, buffer, count, 1);
}

extern s32 func_L00_004FF9A8(PalMenuConnection *connection, s32 mode);
extern s32 func_L00_004FFFC0(PalMenuConnection *connection);

void func_L00_00500ED0(PalMenuConnection *connection)
{
    connection->f30 = 0x5000;
    connection->f20 = func_L00_004FFFC0;
    connection->f24 = 0;
    connection->f2C = 0;
    func_L00_004FF9A8(connection, 0);
}
