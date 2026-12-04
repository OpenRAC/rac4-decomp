#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 first, second;
    u8 pad14[8];
    s32 third, fourth, percentage;
} Record;

extern s32 func_0054C0A8(s32 item, s32 index);
extern const Record *func_0054BF18(s32 record);
extern void func_L01_00654E98(s32 arg0);
extern s32 func_004FD330(s32 item);
extern s32 func_L01_006C6878(s32 item);
extern s32 func_0045E850(s32 id);
extern s32 func_0011D920(char *, char *, ...);
extern void func_L01_005DBF28(s32, char *);
extern s32 func_0048ACE8(void *q, s32 a, void *buf);
extern s32 func_0048ABD8(void *q, s32 a, s32 b, s32 c, s32 d);

extern s32 D_00171C28[];
extern s32 D_0021DE40;
extern char D_00359400[];
extern char D_00220588[];
extern s32 D_00222EF8;
s32 D_00220598 = 0;

void func_L01_00654C20(s32 item, s32 index) {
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
    if ((D_00171C28[group] >> shift) & 1) {
        return;
    }
    D_00171C28[group] |= 1 << shift;
    func_L01_00654E98(func_0054C0A8(item, index));
    if (func_004FD330(item) >= 15) {
        func_L01_00654E98(func_L01_006C6878(item));
    }
    all = 1;
    for (i = 1; i < 20; i++) {
        if (func_L01_006C6878(i) != 0 && func_004FD330(i) < 15) {
            all = 0;
            break;
        }
    }
    if (all) {
        func_L01_00654E98(0xBC);
    }
    if (D_0021DE40 < 6) {
        return;
    }
    rec = func_0054BF18(func_0054C0A8(item, index));
    buf = D_00359400;
    fmt = D_00220588;
    name = func_0045E850(rec->first);
    label = func_0045E850(0x2A);
    pct = (s32)((f32)rec->percentage * 0.01f) * 100;
    func_0011D920(buf, fmt, name, label, pct, func_0045E850(0x282));
    func_L01_005DBF28(0, buf);
    if (func_0048ACE8(&D_00222EF8, D_00220598, 0) == 0) {
        D_00220598 = func_0048ABD8(&D_00222EF8, 4, 6, 0, 0);
    }
}
