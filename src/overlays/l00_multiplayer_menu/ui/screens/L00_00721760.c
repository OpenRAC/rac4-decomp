#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern void func_005C17B0(void *, void *, s32);
extern s32 func_L00_005C9F50(s32 arg0);
extern f32 func_L00_0069C148(s32 handle);
extern void text_copy_truncated(char *out, const char *text, s32 preserve, f32 scale, f32 width, f32 fraction);
extern s32 func_L00_007698F0(u8 *arg0);
extern u8 D_00220E40[];
extern u8 *mp_session;

typedef struct Type1 Type1;

typedef struct {
    u8 pad00[0x24];
    s32 (*f24)(Type1 *, s32, s32);
    u8 pad28[0x58];
    void (*f80)(Type1 *, s32, char **);
    u8 pad84[0x20];
    void (*fA4)(Type1 *, s32);
    s32 (*fA8)(Type1 *);
    u8 padAC[0x74];
    f32 (*f120)(Type1 *);
} Type2;

struct Type1 {
    u8 pad00[0x58];
    Type2 *f58;
};

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
    char f20[1];
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    Type4 **f8;
} Type5;

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    u8 pad38[0x398];
    u8 f3D0;
    u8 pad3D1[3];
    s32 f3D4;
    u8 f3D8;
    u8 pad3D9[7];
    s32 f3E0;
    u8 pad3E4[4];
    Type5 f3E8[1];
} Type6;

typedef struct {
    u8 pad00[0xBC];
    Type1 *fBC;
    u8 padC0[0x180];
    s32 f240;
    u8 pad244[0x30];
    u8 f274;
    u8 pad275[3];
    s32 f278;
    s32 f27C;
    s32 f280[0x40];
} Type3;

/* Rebuild the menu list from the current category when the selection counter changes. */
void func_L00_00721760(Type3 *arg0) {
    char *strings[0x40];
    Type6 *st = *(Type6 **)(mp_session + 0x3C);
    Type5 *cat = NULL;

    if (st->f3D0 && st->f3D4 >= 0) {
        cat = &st->f3E8[st->f3D4];
    }
    if (arg0->f274 && !st->f3D8) {
        arg0->f278 = st->f3E0;
        func_L00_007698F0((u8 *)st);
        arg0->f274 = 0;
    }
    if (cat != NULL && st->f3E0 != arg0->f278) {
        s32 prev = -1;
        s32 n;
        s32 sel;
        s32 i;

        arg0->f278 = st->f3E0;
        {
            s32 v = cat->f4;
            s32 max = v;
            if (v > 0x40) {
                max = 0x40;
            }
            arg0->f27C = max;
        }
        {
            s32 cur = arg0->fBC->f58->fA8(arg0->fBC);
            if (cur != -1) {
                prev = arg0->f280[cur];
            }
        }
        n = 1;
        arg0->f280[0] = st->f34;
        sel = 0;
        for (i = 0; i < arg0->f27C; i++) {
            Type4 *item = cat->f8[i];
            if (item->f1C == arg0->f280[0]) {
                strings[0] = item->f20;
            } else {
                strings[n] = item->f20;
                arg0->f280[n] = item->f1C;
                n++;
            }
            if (prev == item->f1C) {
                sel = n;
            }
        }
        if (arg0->f27C > 0) {
            {
                char buf[0x40][0x50];
                s32 j;
                for (j = 0; j < arg0->f27C;) {
                    s32 len = libc_strlen((u8 *)strings[j]);
                    func_005C17B0(buf[j], strings[j], len);
                    text_copy_truncated(strings[j], buf[j], 0, arg0->fBC->f58->f120(arg0->fBC),
                                      func_L00_0069C148(arg0->f240 | 0x24), 0.95f);
                    j++;
                }
            }
            arg0->fBC->f58->f24(arg0->fBC, 4, 0);
            arg0->fBC->f58->f80(arg0->fBC, arg0->f27C, strings);
            arg0->fBC->f58->fA4(arg0->fBC, sel);
        } else {
            char *items[2] = { (char *)D_00220E40, (char *)func_L00_005C9F50(0x101B) };
            Type1 *obj = arg0->fBC;
            obj->f58->f24(obj, 3, 0);
            arg0->fBC->f58->f80(arg0->fBC, 2, items);
            arg0->fBC->f58->fA4(arg0->fBC, sel);
        }
    }
}
