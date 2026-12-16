/* C adapted from the rac3 decomp. */
#include "common.h"

typedef struct {
    u8 pad0[0x60];
    u8 name[0xC8];
    s32 max;
    u8 pad12C[0x140 - 0x12C];
    u8 bits[0x20];
    u8 active;
    u8 text[0xCB];
    s32 len;
    s32 cur;
} Editor;

extern void func_0011A9EC(void *, void *);
extern s32 func_0011AB04(void *);
extern void func_0011AFC8(void *, void *, s32);
extern void *func_0011A370(void *, void *, s32);

s32 func_L00_007169C0(Editor *o, s32 key) {
    s32 c4;
    s32 c3;
    s32 j;
    s32 cur;
    u8 c;
    u8 start1;
    u8 start2;
    s32 ret;

    ret = 0;
    if (key == 7) {
        o->active ^= 1;
        if (o->active != 0) {
            func_0011A9EC(o->text, o->name);
            o->len = func_0011AB04(o->text);
            o->cur = o->len - 1;
            if (o->cur < 0) {
                o->len = 1;
                o->cur = 0;
                o->text[0] = 'A';
            }
        } else {
            while (o->text[o->len - 1] == ' ') {
                o->text[o->len - 1] = 0;
                o->len--;
                if (o->len == 0) {
                    break;
                }
            }
            if (o->len > 0) {
                func_0011AFC8(o->name, o->text, o->len);
            }
            o->name[o->len] = 0;
        }
        ret = 1;
    } else if (key == 5) {
        if (o->active == 1) {
            o->active = 0;
            ret = 1;
        }
    } else if (o->active != 0) {
        if (key == 4) {
            if (o->cur < o->max - 1) {
                if (o->cur < o->max - 2) {
                    for (j = o->max - 1; o->cur < j; j--) {
                        o->text[j] = o->text[j - 1];
                    }
                    if (o->len < o->max) {
                        o->len = o->len + 1;
                    }
                }
                c4 = o->cur;
                o->cur = c4 + 1;
                if (o->cur == 0) {
                    o->text[0] = 'A';
                } else {
                    o->text[o->cur] = o->text[c4];
                }
                if (o->len - 1 < o->cur) {
                    o->len = o->cur + 1;
                }
            }
        } else if (key == 3) {
            c3 = o->cur;
            if (c3 < 0) {
                goto done;
            }
            if (c3 < o->len - 1) {
                if (c3 > 0) {
                    func_0011A370((u8 *)(c3 + (s32)o + 0x160), (u8 *)(c3 + (s32)o + 0x161), o->max - c3);
                    o->cur = o->cur - 1;
                    o->len = o->len - 1;
                } else {
                    func_0011A370(&o->text[0], &o->text[1], o->max - 1);
                    o->len = o->len - 1;
                }
            } else {
                o->len = o->len - 1;
                o->cur = c3 - 1;
            }
        }
        cur = o->cur;
        if (o->cur >= 0) {
            if (key == 1) {
                c = o->text[cur];
                start1 = c;
                do {
                    if (c < 0xFF) {
                        c++;
                    } else {
                        c = 0;
                    }
                    if ((o->bits[c >> 3] >> (c & 7)) & 1) {
                        break;
                    }
                } while (c != start1);
                o->text[o->cur] = c;
            } else if (key == 2) {
                c = o->text[cur];
                start2 = c;
                do {
                    if (c != 0) {
                        c--;
                    } else {
                        c = 0xFF;
                    }
                    if ((o->bits[c >> 3] >> (c & 7)) & 1) {
                        break;
                    }
                } while (c != start2);
                o->text[o->cur] = c;
            } else if (key == 11) {
                if (o->text[cur] >= 'A' && o->text[cur] <= 'Z') {
                    o->text[o->cur] = o->text[cur] + 0x20;
                } else if (o->text[cur] >= 'a' && o->text[cur] <= 'z') {
                    o->text[o->cur] = o->text[cur] - 0x20;
                } else {
                    o->text[cur] = 'A';
                }
            } else if (key == 14) {
                if (o->text[cur] < '0' || o->text[cur] > '9') {
                    o->text[cur] = '0';
                }
            }
        }
done:
        ret = 1;
    }
    return ret;
}
