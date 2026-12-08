/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 656 / disc 668.
 *
 * The constructor uses different input registers and places its allocation and error paths differently.
 * The allocation slot and the 0x90-byte record stride are retained. The wrapper 01EAB288 uses its shared one-output-pointer declaration.
 * 3/14 checked references match at their offsets. 11/11 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EBDA08 nonmatching/pal/net/func_01EBDA08.c --diff
 */
#include "common.h"
#include "net_word_pair.h"

typedef struct {
    s32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} PalNetConnectionArgs;

typedef struct {
    u8 pad00[4];
    s32 f04;
    s32 allocated;
    u8 pad0C[8];
    u8 pool[0x18];
    u8 primary[0x10];
    u8 secondary[0x10];
    u32 moment[2];
    u8 pad54[0xC];
    u32 f60;
    u32 f64;
    u32 f68;
    u32 f6C;
    u32 f70;
    u32 f74;
    u32 f78;
    u16 f7C;
    u8 pad7E[0xA];
    s32 f88;
    u8 pad8C[0x10];
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    u8 padB0[8];
} PalNetConnection;

typedef struct {
    u8 pad00[0x14];
    void (*initialize)(s32, s32);
} PalNetConnectionCallbacks;

extern PalNetConnectionCallbacks *D_00168220;
extern s32 func_01EA9550(s32 *out, s64 size);
extern s32 func_01EB5FB0(void *pool, u32 size, u32 stride);
extern s32 func_01EB6168(char *destination, s32 *pool, u32 count);
extern s32 func_01EC20E8(PalNetConnection *connection);
extern u32 func_01EBD758(u32 mask);
extern s32 func_01EBD750(void);
extern void func_01EBDCA8(PalNetConnection *connection);
extern void func_01EA8EC8(s32 handle, s32 flags);

/* Builds a connection from its configuration and releases partial allocations on error. */
s32 func_01EBDA08(PalNetConnection **out, const PalNetConnectionArgs *args)
{
    union {
        s32 address;
        PalNetConnection *connection;
    } memory;
    s32 result;
    PalNetConnection *connection;
    PalNetConnectionCallbacks **callbacks;
    u32 record_count;

    memory.address = 0;
    if (out == NULL) {
        return 2;
    }
    *out = NULL;
    if (args->f2C == 0 || args->f30 == 0 || args->f34 == 0) {
        return 2;
    }
    goto allocate;
initialize:
    connection = memory.connection;
    connection->f60 = args->f04;
    connection->fA0 = args->f2C;
    connection->f64 = args->f0C;
    connection->f68 = args->f10;
    connection->fA4 = args->f30;
    connection->f6C = args->f08;
    connection->fA8 = args->f34;
    connection->fAC = args->f38;
    connection->f70 = args->f14;
    connection->f74 = args->f18;
    connection->f9C = args->f00;
    connection->f88 = args->f24;
    if (connection->f60 == 0) connection->f60 = 1;
    if (connection->f64 == 0) connection->f64 = 0x1000;
    if (connection->f68 == 0) connection->f68 = 0x1000;
    if (connection->f6C == 0) connection->f6C = 0x5A8;
    if (connection->f70 == 0) connection->f70 = 0x1E;
    connection->f78 = func_01EBD758(0x3FF);
    connection->f7C = func_01EBD758(0xFFFF);
    connection = memory.connection;
    record_count = connection->f60;
    func_01EA9550(&connection->allocated, (u32)(record_count * 0x90));
    connection = memory.connection;
    if (connection->allocated == 0) {
        result = 0x64;
        goto cleanup;
    }
    result = func_01EB5FB0(connection->pool, args->f1C, 0x40);
    if (result != 0) goto cleanup;
    result = func_01EB6168((char *)memory.connection->primary,
                          (s32 *)memory.connection->pool, memory.connection->f68);
    if (result != 0) goto cleanup;
    if (args->f20 != 0) {
        result = func_01EB6168((char *)memory.connection->secondary,
                              (s32 *)memory.connection->pool, memory.connection->f64);
        if (result != 0) goto cleanup;
    }
    result = func_01EC20E8(memory.connection);
    if (result != 0) goto cleanup;
    callbacks = &D_00168220;
    if (*callbacks != NULL) {
        func_01EA8EC8(-1, args->f28);
        (*callbacks)->initialize(-1, 0);
    } else {
        func_01EA8EC8(-1, 0);
    }
    memory.connection->f04 = func_01EBD750();
    *out = memory.connection;
    func_01EAB288(memory.connection->moment);
    return result;

allocate:
    func_01EA9550(&memory.address, sizeof(PalNetConnection));
    if (memory.connection != NULL) goto initialize;
    result = 0x64;
cleanup:
    func_01EBDCA8(memory.connection);
    return result;
}
