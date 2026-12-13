#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 first, second;
    u8 pad14[8];
    s32 third, fourth, percentage;
} Record;

extern s32 func_0054AB40(s32 item, s32 index);
extern const Record *func_0054A9B0(s32 record);
extern void func_L01_0064FD68(s32 arg0);
extern s32 func_004FC2C0(s32 item);
extern s32 func_L01_006C1130(s32 item);
extern s32 func_0045E038(s32 id);
extern s32 func_0011D920(char *, char *, ...);
extern void func_L01_005D7478(s32, char *);
extern s32 func_0048A230(void *q, s32 a, void *buf);
extern s32 func_0048A120(void *q, s32 a, s32 b, s32 c, s32 d);

extern s32 D_00171BA8[];
extern s32 D_0021DDB8;
extern char D_00359400[];
extern char D_002204D0[];
extern s32 D_00222DF8;
s32 D_002204E0 = 0;

void func_L01_0064FAF0(s32 item, s32 index) {
    const Record *rec;
    s32 group;
    s32 shift;
    s32 all;
    s32 i;
    s32 name;
    s32 label;
    s32 pct;
    char *buf;
    char *fmt;

    group = (item - 1) % 20;
    shift = index - group * 30;
    if ((D_00171BA8[group] >> shift) & 1) {
        return;
    }
    D_00171BA8[group] |= 1 << shift;
    func_L01_0064FD68(func_0054AB40(item, index));
    if (func_004FC2C0(item) >= 15) {
        func_L01_0064FD68(func_L01_006C1130(item));
    }
    all = 1;
    for (i = 1; i < 20; i++) {
        if (func_L01_006C1130(i) != 0 && func_004FC2C0(i) < 15) {
            all = 0;
            break;
        }
    }
    if (all) {
        func_L01_0064FD68(0xBC);
    }
    if (D_0021DDB8 < 6) {
        return;
    }
    rec = func_0054A9B0(func_0054AB40(item, index));
    buf = D_00359400;
    fmt = D_002204D0;
    name = func_0045E038(rec->first);
    label = func_0045E038(0x2A);
    pct = (s32)((f32)rec->percentage * 0.01f) * 100;
    func_0011D920(buf, fmt, name, label, pct, func_0045E038(0x282));
    func_L01_005D7478(0, buf);
    if (func_0048A230(&D_00222DF8, D_002204E0, 0) == 0) {
        D_002204E0 = func_0048A120(&D_00222DF8, 4, 6, 0, 0);
    }
}
