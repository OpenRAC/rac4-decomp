/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "net_configured_address.h"

typedef struct { NetAddressWords f0 __attribute__((packed)); s32 f8; } Type3;
struct NetAddressCompletionContext { char pad[0x400]; Type3 *f400; };
typedef struct { s32 f0; u8 f4[16]; s32 f14; } Type5;
typedef struct { s32 f0; s32 f4; Type5 f8[2]; } Type6;

extern Type6 D_1AFD40[];
extern void (*D_1AFD78)(Type6 *);

/* Records the completion and reports the two configured addresses. */
void func_01EA5278__pal(NetAddressSession *arg0, s32 arg1, NetAddressWords arg2, s32 arg3, NetAddressCompletionContext *arg4) {
    Type5 *out;
    NetConfiguredAddress *in;
    u32 i;

    if (arg1 == 0) {
        D_001AF8F8.entries[0].fC = arg3;
        D_001AF8F8.entries[0].f4.words = arg2;
        if (arg4 != 0 && arg4->f400 != 0) {
            arg4->f400->f0 = arg2;
            arg4->f400->f8 = arg3;
        }
    }
    D_1AFD40[0].f4 = arg1 ? 0x25 : 0;
    D_1AFD40[0].f0 = 1;
    out = D_1AFD40[0].f8;
    in = D_001AF8F8.entries;
    for (i = 0; i < 2; i++) {
        out->f0 = in->f0;
        out->f14 = in->fC;
        func_01EA8C38(out->f4, in->f4.words);
        in++;
        out++;
    }
    D_1AFD78(&D_1AFD40[0]);
}
