/* Not matching yet: BYTES 57/428 (tools/try_func.py func_L00_00765DA8 --diff). Not part of the build. */
/* cflags: -O3 -G8 */
#include "common.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1c;
    u8 pad1d[0x44 - 0x1d];
    void *f44;
    void *f48;
    u8 pad4c[0x60 - 0x4c];
    void *f60;
    char *f64;
} State;

typedef struct {
    s32 f0;
    u8 pad4[0x2d - 4];
    u8 f2d;
    u8 pad2e[0x12c - 0x2e];
    s32 f12c;
} Arg0;

typedef struct {
    u16 f0;
    u8 pad[0x13];
    u8 f15[0x1b];
} Temp;

typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u8 pad38[0x2c4 - 0x38];
    s32 f2c4;
} D172160T;

extern State *D_002233A4;
extern u16 D_002217B8[];
extern D172160T D_172160;

extern char *func_0011A9EC(char *, char *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_01ED6718(void *, void *, s32);
extern void func_0015CC28(void);
extern s32 func_L00_00774650(u8 *arg0, s32 arg1);

s32 func_L00_00765DA8(Arg0 *arg0, s32 arg1) {
    State *st = D_002233A4;
    Temp tmp;
    s32 var_s1 = 1;

    tmp.f0 = D_002217B8[0];
    func_0011A9EC((char *)tmp.f15, st->f64);
    arg0->f2d = 1;
    st->f0 = 1;
    st->f8 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED6718(&tmp, (void *)func_0015CC28, 0));

    for (;;) {
        if (arg0->f2d != 0) {
            if (func_0015B558() != 0 || D_172160.f2c4 != 0) {
                st->f10 = 0xB;
                if (st->f14 == 0)
                    st->f14 = 0xB;
                goto block_7;
            }
            st->f1c = 1;
            func_0015A050();
            st->f1c = 0;
            if (func_L00_00774650((u8 *)st, 1) == 0) {
block_7:
                var_s1 = 0;
                break;
            }
            continue;
        }
        break;
    }

    st->f0 = 0;
    arg0->f2d = 0;
    if (var_s1 != 0) {
        if (arg0->f12c != 0) {
            if (arg1 == 0) {
                st->f10 = 0xB;
                if (st->f14 == 0)
                    st->f14 = 0xB;
                var_s1 = 0;
            }
        }
        if (arg1 != 0)
            func_0015B548(0);
        if (var_s1 != 0) {
            st->f10 = 0;
            st->f14 = 0;
        }
    }

    st->f60 = st->f60;
    ((u8 *)st->f60)[0x168] = 0;
    ((u8 *)st->f44)[0x14] = 0;
    ((u8 *)st->f48)[0x5] = 0;
    arg0->f0 = -1;
    D_172160.f34 = -1;
    return var_s1;
}
