/* Not matching yet: BYTES 27/624 (10 words differ) (tools/try_func.py func_L00_007232A0 --diff). Not part of the build. */
#include "common.h"

extern s32 func_0011AB04(u8 *);
extern void func_L00_005C17B0(void *, void *, s32);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_0076AB38(u8 *);
extern u8 D_00220E80[];
extern u8 *D_002233A4;

typedef struct Type1 Type1;

typedef struct {
    u8 pad00[0x20];
    void (*f20)(Type1 *, s32, s32);
    s32 (*f24)(Type1 *, s32, s32);
    u8 pad28[0x58];
    void (*f80)(Type1 *, s32, char **);
    u8 pad84[0x20];
    void (*fA4)(Type1 *, s32);
    s32 (*fA8)(Type1 *);
} Type2;

struct Type1 {
    u8 pad00[0x58];
    Type2 *f58;
};

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
    u8 pad20[8];
    char f28[1];
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    Type4 **f8;
} Type5;

typedef struct {
    u8 pad00[0x478];
    u8 f478;
    u8 pad479[3];
    s32 f47C;
    u8 f480;
    u8 pad481[7];
    s32 f488;
    u8 pad48C[4];
    Type5 f490[1];
} Type6;

typedef struct {
    u8 pad00[0xBC];
    Type1 *fBC;
    u8 padC0[4];
    Type1 *fC4;
    u8 padC8[0x19C];
    u8 f264;
    u8 pad265[3];
    s32 f268;
    u8 pad26C[0x10];
    s32 f27C;
    s32 f280[0x40];
} Type3;

typedef struct {
    char *s[2];
} Items;

/* Rebuilds the menu list from the current category when the selection counter changes. */
void func_L00_007232A0(Type3 *arg0) {
    char *strings[0x40];
    Type6 *st = *(Type6 **)(D_002233A4 + 0x3C);
    Type5 *cat = NULL;

    if (st->f478 && st->f47C >= 0) {
        cat = &st->f490[st->f47C];
    }
    if (arg0->f264 == 1 && !st->f480) {
        arg0->f268 = st->f488;
        func_L00_0076AB38((u8 *)st);
        arg0->f264 = 0;
    }
    if (cat != NULL && st->f488 != arg0->f268) {
        s32 prev = -1;
        s32 max;
        s32 sel;
        s32 i;

        arg0->f268 = st->f488;
        {
            s32 v = cat->f4;
            max = v < 0x41 ? v : 0x40;
        }
        arg0->f27C = max;
        {
            s32 cur = arg0->fBC->f58->fA8(arg0->fBC);
            if (cur != -1) {
                prev = arg0->f280[cur];
            }
        }
        sel = 0;
        for (i = 0; i < arg0->f27C; i++) {
            Type4 *item = cat->f8[i];
            strings[i] = item->f28;
            arg0->f280[i] = item->f1C;
            if (prev == item->f1C) {
                sel = i;
            }
        }
        if (arg0->f27C > 0) {
            {
                char buf[0x40][0x50];
                s32 j;
                for (j = 0; j < arg0->f27C;) {
                    func_L00_005C17B0(buf[j], strings[j], func_0011AB04((u8 *)strings[j]));
                    strings[j] = buf[j];
                    j++;
                }
            }
            arg0->fBC->f58->f80(arg0->fBC, arg0->f27C, strings);
            arg0->fBC->f58->fA4(arg0->fBC, sel);
            arg0->fBC->f58->f24(arg0->fBC, 4, 0);
            arg0->fC4->f58->f20(arg0->fC4, 2, 0);
        } else {
            Type1 *obj;
            Items items = (Items){ { (char *)D_00220E80, (char *)func_L00_005C9F50(0x101D) } };

            obj = arg0->fBC;
            obj->f58->f80(obj, 2, items.s);
            arg0->fBC->f58->f24(arg0->fBC, 3, 0);
            arg0->fC4->f58->f20(arg0->fC4, 1, 0);
        }
    }
}
