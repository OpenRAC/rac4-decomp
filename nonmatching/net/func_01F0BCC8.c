/* Not matching yet: BYTES 6/260 (tools/try_func.py func_01F0BCC8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls -fno-schedule-insns2 */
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
    s32 fBC;
    s32 fC0;
    s32 fC4;
};

s32 func_01EE3960(void *);
s32 func_01EE3AAC(void *);
s32 func_01EE3AC0(void *);
s32 func_01EF308C(s32, void *, void *);
s32 func_01EF3164(s32, void *, void *);
s32 func_01EF31D0(s32, void *, void *);
s32 func_01EF328C(s32, void *, void *);
s32 func_01EF339C(s32, void *, void *);
void func_01EF382C();
void func_01F06988(s8 *);
void func_01F0BBF8(u8 *);
s32 func_01F0BEE0(Type1 *, s32, void *);

extern u8 D_00171088[];
extern s32 D_0019E730[];
extern s32 D_0019E740[];
extern s32 D_0019E750[];
extern s32 D_0019E758[];
extern s32 D_0019E768[];
extern s32 D_0019E778[];

void func_01F0BCC8(Type1 *arg0)
{
    s32 temp_v0;

    func_01EF382C();
    arg0->fB0 = D_00171088;
    func_01F0BBF8((u8 *)arg0);
    func_01EF308C(arg0->f0, D_0019E730, &arg0->fB4);
    func_01EF3164(arg0->f0, D_0019E740, &arg0->fBC);
    func_01EF31D0(arg0->f0, D_0019E750, &arg0->fB8);
    arg0->f30 = -0x100;
    arg0->f2C = -1;
    func_01EF328C(arg0->f0, D_0019E758, &arg0->f30);
    func_01EF328C(arg0->f0, D_0019E768, &arg0->f2C);
    func_01EF339C(arg0->f0, D_0019E778, &arg0->fA0);
    func_01F0BEE0(arg0, arg0->f0, &arg0->fC4);
    if (func_01EE3AC0((void *)arg0->f0) != 0) {
        temp_v0 = func_01EE3AAC((void *)func_01EE3960((void *)arg0->f0));
        arg0->fC0 = temp_v0;
        if (temp_v0 != 0) {
            func_01F06988((s8 *)temp_v0);
        }
    }
}
