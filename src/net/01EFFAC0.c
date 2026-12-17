/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"

typedef struct {
    s32 f0;
    char _p4[0x28];
    s32 f2C;
    s32 f30;
    char _p34[0x6C];
    s32 fA0;
    char _pA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    char fBC[0x80];
    f32 f13C;
    char _p140[0x4];
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
    void *registry;
} Type1;

extern void func_01EF382C(void *, s32, s32);
extern void func_01EFFA10(Type1 *);
extern s32 func_01EF308C(s32, s32, s32 *);
extern s32 func_01EF3164(void *, const u8 *, f32 *);
extern s32 func_01EF31D0(s32, s32, s32 *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 func_01EF339C(s32, void *, void *);
extern s32 func_01EE3A18(void *, const u8 *);
extern s32 func_0011AB04(char *);
extern char *func_01EEDCD0(char *, char *, u32);
extern s32 func_01EE394C(s32 *);
/* The submit wrapper passes both the key and entries on to 01EFFF40. */
extern void func_01F00074(Type1 *, s32, void **);
extern u8 D_001708E8[];
extern char D_0019DA98[];
extern char D_0019DAB0[];
extern u8 D_0019DAC0[];
extern char D_0019DAD0[];
extern char D_0019DAD8[];
extern char D_0019DAE8[];
extern char D_0019DAF8[];
extern char D_0019DB08[];
extern char D_0019DB20[];
extern char D_0019DB38[];
extern char D_0019DB50[];
extern u8 D_0019DB58[];

/* Initialize the submit control, apply its display settings and attach it. */
void func_01EFFAC0(void *object, s32 arg1, s32 arg2, s32 arg3) {
    Type1 *arg0 = object;
    char *name;

    func_01EF382C(arg0, arg1, arg3);
    arg0->fB0 = D_001708E8;
    func_01EFFA10(arg0);
    if (arg2 == 0 || arg1 == 0) {
        func_01F0C090(D_0019DA98, 0x35);
    }
    func_01EF308C(arg0->f0, (s32)D_0019DAB0, &arg0->fB4);
    func_01EF3164((void *)arg0->f0, D_0019DAC0, &arg0->f13C);
    func_01EF31D0(arg0->f0, (s32)D_0019DAD0, &arg0->fB8);
    func_01EF328C(arg0->f0, (s32)D_0019DAD8, &arg0->f30);
    func_01EF328C(arg0->f0, (s32)D_0019DAE8, &arg0->f2C);
    func_01EF328C(arg0->f0, (s32)D_0019DAF8, &arg0->f144);
    func_01EF328C(arg0->f0, (s32)D_0019DB08, &arg0->f148);
    func_01EF328C(arg0->f0, (s32)D_0019DB20, &arg0->f14C);
    func_01EF328C(arg0->f0, (s32)D_0019DB38, &arg0->f150);
    func_01EF339C(arg0->f0, D_0019DB50, &arg0->fA0);
    name = (char *)func_01EE3A18((void *)arg0->f0, D_0019DB58);
    if (name != 0) {
        func_01EEDCD0(arg0->fBC, name, func_0011AB04(name) + 1);
    }
    func_01F00074(arg0, func_01EE394C((s32 *)arg0->f0), (void **)arg2);
}
