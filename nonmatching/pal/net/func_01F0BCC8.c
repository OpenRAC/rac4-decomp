/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls -fno-schedule-insns2 */
/*
 * PAL near match. Stock verdict: BYTES 6/260 (2 words differ).
 * Stock positional PAL relocation audit: 13/20 references agree in both carriers.
 * Object-scoped audit with the observed addresses supplied in memory: 20/20 agree.
 * Observed address identities: D_00171088 -> 0x00171108, D_0019E730 -> 0x0019E7B0, D_0019E740
 * -> 0x0019E7C0, D_0019E750 -> 0x0019E7D0, D_0019E758 -> 0x0019E7D8, D_0019E768 -> 0x0019E7E8,
 * D_0019E778 -> 0x0019E7F8.
 * The read of field 0 and the store of -0x100 to field +0x30 exchange instruction positions
 * +0x6C and +0x7C.
 * The typed constructor forwards all three arguments from the tracked 01F0BB00 caller. It
 * requires a valid allocated record and parse context.
 * The 20/20 temporary result applies only to this object. Global rows for D_0019E730 or
 * D_0019E740 would redirect the distinct native 01F0AAC8 storage. Give the two storages
 * distinct canonical identities before proposing shared mappings.
 * From the clone root:
 * python tools/check_func.py --version pal func_01F0BCC8__pal nonmatching/pal/net/func_01F0BCC8.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0x28];
    s32 f2C;
    s32 f30;
    char _p34[0x6C];
    void *fA0;
    char _pA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    f32 fBC;
    s32 fC0;
    u32 fC4;
};

s32 func_01EE3960(void *);
s32 func_01EE3AAC(void *);
s32 func_01EE3AC0(void *);
s32 func_01EF308C(s32, s32, s32 *);
s32 func_01EF3164(void *, const u8 *, f32 *);
s32 func_01EF31D0(s32, s32, s32 *);
s32 func_01EF328C(s32, s32, s32 *);
s32 func_01EF339C(s32, void *, void *);
void func_01EF382C(void *, s32, s32);
void func_01F06988(s8 *);
void func_01F0BBF8(u8 *);
s32 func_01F0BEE0(s32, s32, u32 *);

extern u8 D_00171088[];
extern char D_0019E730[];
extern char D_0019E740[];
extern char D_0019E750[];
extern char D_0019E758[];
extern char D_0019E768[];
extern char D_0019E778[];

void func_01F0BCC8__pal(void *record, s32 context, s32 options)
{
    Type1 *arg0 = record;
    s32 temp_v0;

    func_01EF382C(record, context, options);
    arg0->fB0 = D_00171088;
    func_01F0BBF8((u8 *)arg0);
    func_01EF308C(arg0->f0, (s32)D_0019E730, &arg0->fB4);
    func_01EF3164((void *)arg0->f0, (const u8 *)D_0019E740, &arg0->fBC);
    func_01EF31D0(arg0->f0, (s32)D_0019E750, &arg0->fB8);
    arg0->f30 = -0x100;
    arg0->f2C = -1;
    func_01EF328C(arg0->f0, (s32)D_0019E758, &arg0->f30);
    func_01EF328C(arg0->f0, (s32)D_0019E768, &arg0->f2C);
    func_01EF339C(arg0->f0, D_0019E778, &arg0->fA0);
    func_01F0BEE0((s32)arg0, arg0->f0, &arg0->fC4);
    if (func_01EE3AC0((void *)arg0->f0) != 0) {
        temp_v0 = func_01EE3AAC((void *)func_01EE3960((void *)arg0->f0));
        arg0->fC0 = temp_v0;
        if (temp_v0 != 0) {
            func_01F06988((s8 *)temp_v0);
        }
    }
}
