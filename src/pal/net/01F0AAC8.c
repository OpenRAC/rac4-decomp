/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

typedef struct ListBox {
    s32 f0;
    u8 pad4[0x28];
    s32 f2C;
    s32 f30;
    u8 pad34[0x6C];
    s32 fA0;
    u8 padA4[0xC];
    void *fB0;
    u8 padB4[0xC];
    s32 *fC0;
    s32 fC4;
    s32 fC8;
    u8 padCC[0xC];
    Type1 *fD8;
    u8 padDC[0x4];
    s32 *fE0;
} ListBox;

extern s32 D_00170F90[];
extern u32 D_0016E3A8[];
extern char D_0019E6E8[];
extern char D_0019E6F8[];
extern char D_0019E708[];
extern u8 D_0019E718[];
extern char D_0019E730[];
extern char D_0019E740[];

extern void func_01EF382C(void *);
extern void func_01F0AA54(char *p);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 func_01EEE13C(void);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);
extern s32 func_01EF0B3C(s32 arg0);
extern Type1 *func_01EF0ADC(Type1 *arg0, s32 arg1);
extern void func_01EF0BA8(Type1 *arg0);

/* Read the list box's colours and item counts from its tag, allocate the
   item arrays and number the visible slots from a running counter. */
void func_01F0AAC8(ListBox *p)
{
    Type1 *t;
    s32 i;
    s32 id;

    func_01EF382C(p);
    p->fB0 = D_00170F90;
    func_01F0AA54((char *)p);
    func_01EF328C(p->f0, (s32)D_0019E6E8, &p->f30);
    func_01EF328C(p->f0, (s32)D_0019E6F8, &p->f2C);
    func_01EF308C(p->f0, (s32)D_0019E708, &p->fC4);
    if (p->fC4 <= 0) {
        func_01F0C090((char *)D_0019E718, 0x3E);
    }
    p->fC0 = (s32 *)func_01EF04A4(func_01EEE13C(), p->fC4 * 4, 0, 0x41, (s32)D_0019E718);
    func_01EF308C(p->f0, (s32)D_0019E730, &p->fC8);
    if (p->fC8 <= 0) {
        func_01F0C090((char *)D_0019E718, 0x45);
    }
    p->fE0 = (s32 *)func_01EF04A4(func_01EEE13C(), p->fC8 * 4, 0, 0x48, (s32)D_0019E718);
    for (i = 0; i < p->fC8; i++) {
        id = D_0016E3A8[0]++;
        p->fE0[i] = id;
    }
    func_01EF339C(p->f0, D_0019E740, &p->fA0);
    t = (Type1 *)func_01EF0B3C(0x10);
    func_01EF0ADC(t, 0);
    p->fD8 = t;
    func_01EF0BA8(t);
}
