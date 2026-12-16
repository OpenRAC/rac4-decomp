/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Conn Conn;
struct Conn {
    char _p0[0x1A2];
    u16 f1A2;
    u16 f1A4;
    char _p1A6[0x1E];
    s32 f1C4;
    char _p1C8[0x40];
    void (*f208)(s32, u16, u16, u8 *, u8, u16, u16 *, u32, u8);
    void (*f20C)(s32, u16, u8 *, u8, u16, u8, u16);
    char _p210[0x8];
    s32 f218;
};

extern s32 func_01EA9800(u8 *arg0, u8 *arg1);
extern s32 func_01EA9850(u8 *arg0, u16 *arg1);
extern s32 func_01EABFD0(u32 arg0);
extern void *func_0011A370(void *, const void *, u32);

/* Parses a received message of kind 1-14 and passes its fields to the f208 or f20C callback. */
s32 func_01EBC660__pal(Conn *c, u16 arg1, u8 *p, u32 size) {
    u8 data[0x80];
    u16 list[0x3F8];
    u8 kind;
    u16 v;
    u8 len;
    u16 ext;
    u32 off;
    u16 from;
    u16 id;
    u32 count;
    u32 type;

    count = 0;
    id = 0;
    from = 0xFFFF;
    len = 0;
    ext = 0;
    func_01EA9800(p + 2, &kind);
    type = kind;
    switch (type) {
    case 7:
    case 8:
    case 9:
    case 10:
        func_01EA9850(p + 3, &v);
        id = v;
        if (type == 7) {
            func_01EA9850(p + 5, &v);
            from = v;
        }
        if (type == 8) {
            from = c->f1A4;
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
        func_01EA9800(p + 3, &len);
        off = 4;
        if (len & 0x80) {
            func_01EA9850(p + 4, &ext);
            off = 6;
            len &= 0x7F;
        }
        func_0011A370(data, p + off, len);
        off += len;
        switch (type) {
        case 11:
            func_01EA9850(p + off, &v);
            off += 2;
            if (off < size) {
                count = v;
                func_0011A370(list, p + off, count * 2);
            } else {
                count = 1;
                list[0] = v;
            }
            break;
        case 12:
            count = 1;
            list[0] = c->f1A4;
            break;
        case 13:
        case 14:
            count = 1;
            list[0] = 0xFFFF;
            break;
        }
        break;
    case 1:
    case 2:
    case 3:
        func_01EA9850(p + 3, &v);
        id = v;
        if (func_01EABFD0(id) == 0) {
            return 2;
        }
        break;
    case 4:
    case 5:
    case 6:
        func_01EA9800(p + 3, &len);
        off = 4;
        if (len & 0x80) {
            func_01EA9850(p + 4, &ext);
            off = 6;
            len &= 0x7F;
        }
        func_0011A370(data, p + off, len);
        break;
    default:
        return 4;
    }
    if (c->f1A4 != c->f1A2) {
        if (c->f208 != NULL) {
            c->f208(c->f218, from, id, data, len, ext, list, count, type);
        }
    } else if (c->f1C4 != 0) {
        if (c->f20C != NULL) {
            c->f20C(c->f218, id, data, len, ext, type, arg1);
        }
    } else {
        if (c->f208 != NULL) {
            c->f208(c->f218, from, id, data, len, ext, list, count, type);
        }
    }
    return 0;
}
