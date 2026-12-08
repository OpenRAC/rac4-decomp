/* cflags: -mno-split-addresses */
#include "net_transfer_record.h"

typedef struct {
    u8 pad00[0xC];
    s32 fC;
    NetTransferQueue queue;
    u8 pad28[0x7C - 0x28];
    s32 f7C;
} Context;

s32 func_01EA7538(void);
s32 func_01EA76E8(s32);
s32 func_01EA95C0(s32 *);

s32 func_01EF5838(Context *arg0) {
    func_01EA95C0(&arg0->f7C);
    func_01EA6D00(&arg0->queue);
    func_01EA76E8(arg0->fC);
    func_01EA7538();
    return 1;
}
