/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 43/292 (20 words differ).
 *
 * Register allocation and the final stores to the submission record still differ.
 * The PAL callee at 01EC9A08 forwards the index and preserves the returned pointer. Its mapped C owner declares void(void), so the source contract must be reconciled before landing.
 * 6/6 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ECC2E8 nonmatching/pal/net/func_01ECC2E8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x100];
    u32 limit;
    u8 pad104[0x74];
    s32 *enabled;
} NetState;

typedef struct {
    u8 pad00[0x404];
    u32 f404;
    u8 pad408[0x58];
    s32 f460;
} NetConnection;

typedef struct {
    NetConnection *connection;
    u8 type;
    u8 pad05[3];
    s32 operation;
    u32 target;
    u8 pad10[0x24];
    s32 f34;
    s32 length;
    u8 *payload;
} NetSubmitRequest;

typedef struct {
    s32 words[12];
} NetSubmitResponse;

extern NetState *D_00167FB8;
extern NetConnection *D_001B7410;
extern u8 *func_01EC9A08(u32 index);
extern s32 func_01EC9B08(s32 *out, void *connection);
extern s32 func_01EA1270(NetSubmitRequest *, NetSubmitResponse *, s32);
extern void func_0011A518(void *dest, s32 value, s32 size);

/* Submits a one-byte request for a valid connection index. */
void func_01ECC2E8(u32 target, u32 index)
{
    NetSubmitRequest request;
    NetSubmitResponse response;
    struct { s32 current; u8 payload; } local;
    NetConnection *connection;
    u8 *slot;
    NetState **state = &D_00167FB8;

    if (index >= (*state)->limit) {
        return;
    }
    connection = D_001B7410;
    if (connection == NULL) {
        return;
    }
    slot = func_01EC9A08(index);
    if (slot != NULL && func_01EC9B08(&local.current, connection) == 0 && (u32)local.current < 256) {
        if ((*state)->enabled[slot[3]] != 0 && connection->f404 != local.current && target == (u32)-1) {
            target = local.current;
        }
        local.payload = index;
        func_0011A518(&request, 0, sizeof(request));
        request.type = 0x50;
        request.target = target;
        request.operation = 5;
        request.payload = &local.payload;
        request.f34 = connection->f460;
        request.length = 1;
        request.connection = connection;
        func_01EA1270(&request, &response, 0);
    }
}
