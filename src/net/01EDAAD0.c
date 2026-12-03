/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct __attribute__((packed)) {
    u16 e0;
    u16 e2;
    u16 e4;
    u16 e6;
} Rec8;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    Type3 **f8;
} Type2;

typedef struct {
    Rec8 *f0;
    u16 f4;
    u16 f6;
} Type1;

typedef struct {
    Type2 *f0;
    s32 f4;
    u16 f8;
    u16 fA;
    Rec8 fC[1];
} Type4;

extern s32 func_01EA9550(s32 *arg0, s64 arg1);
extern s32 func_01EA95C0(s32 *arg0);
extern void func_01EDA950();
extern s32 func_01EDA990(Type1 *arg0);

/* Builds a block of arg1's records headed by arg0, or frees it and returns NULL when a record does not match the table. */
Type4 *func_01EDAAD0(Type2 *arg0, Type1 *arg1) {
    Rec8 rec;
    Type4 *sp10;
    u32 idx;
    s32 i;
    s32 bad;

    bad = 0;
    sp10 = 0;
    if (arg0 == 0) {
        return 0;
    }
    if (arg1 == 0) {
        return 0;
    }
    func_01EA9550((s32 *)&sp10, arg1->f6 * 8 + 0xC);
    if (sp10 == 0) {
        return 0;
    }
    sp10->f8 = arg1->f6;
    sp10->fA = arg1->f4 + 8;
    sp10->f0 = arg0;
    for (i = 0; i < arg1->f6; i++) {
        rec = arg1->f0[i];
        idx = rec.e0;
        if (rec.e4 != arg0->f8[idx]->f10) {
            bad = 1;
            break;
        }
        if (arg0->f8[idx]->f4 != rec.e2) {
            bad = 1;
            func_01EDA950(rec.e2);
            func_01EDA950(arg0->f8[idx]->f4);
            break;
        }
        sp10->fC[i] = rec;
    }
done:
    sp10->f4 = func_01EDA990(arg1);
    if (bad != 0 && sp10 != 0) {
        func_01EA95C0((s32 *)&sp10);
        sp10 = 0;
    }
    return sp10;
}
