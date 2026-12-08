/* cflags: @ee32-040921 -O2 -G0 */
#include "net_transfer_record.h"

typedef struct {
    u8 pad00[0x54];
    NetTransferQueue first;
    NetTransferQueue second;
} NetTransferPair;

extern s32 func_01EA95C0(s32 *);
void func_01EC4DF0(s32 handle) {
    if (handle != 0) {
        func_01EA6D00(&((NetTransferPair *)handle)->first);
        func_01EA6D00(&((NetTransferPair *)handle)->second);
        func_01EA95C0(&handle);
    }
}
