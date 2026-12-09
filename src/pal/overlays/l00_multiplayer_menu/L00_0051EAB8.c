/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004E2440.c, func_L39_004E27B8. */
typedef struct {
    u8 pad00[4];
    u32 flags;
    s32 bits;
    u8 prime[0x14];
    u8 generator[0x14];
    u8 publicKey[0x14];
    u8 privateKey[0x14];
    void *order;
    u8 pad60[4];
    void *montgomery;
} MenuKeyExchange;

typedef struct {
    u8 pad00[8];
    MenuKeyExchange *exchange;
} MenuKeyExchangeContext;

extern void *func_L00_005381D8(void);
extern void func_L00_00538258(void *);
extern s32 func_L00_0053C068(void *, void *, s32, s32, s32);
extern s32 func_L00_00538C40(void *, void *, void *, void *, void *, void *);

s32 func_L00_0051EAB8(MenuKeyExchangeContext *context, s32 command, void *argument, s32 mode)
{
    void *workspace;
    MenuKeyExchange *exchange;
    s32 result;

    if (command != 5) {
        return 2;
    }
    workspace = func_L00_005381D8();
    if (workspace == NULL) {
        return 1;
    }
    exchange = context->exchange;
    if (!(exchange->flags & 1)) {
        result = 3;
    } else if (exchange->order == NULL) {
        result = 4;
    } else {
        if (!(mode & 1) || !(exchange->flags & 4)) {
            func_L00_0053C068(exchange->privateKey, exchange->order, exchange->bits, 1, 0);
        }
        result = func_L00_00538C40(exchange->montgomery, exchange->publicKey, exchange->generator,
                                  exchange->privateKey, NULL, workspace);
        if (result == 0) {
            exchange->flags |= 6;
        }
    }
    if (workspace != NULL) {
        func_L00_00538258(workspace);
    }
    return result;
}
