/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE 2068/2036. The switch preserves the state transitions. Saved constants, branch form and sign-extension scheduling differ.
 * Compare with: python tools/check_func.py --version pal func_L00_005026A8 nonmatching/pal/l00_multiplayer_menu/func_L00_005026A8.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type4 Type4;
typedef struct Type5 Type5;
typedef struct Type6 Type6;
typedef struct Type7 Type7;
typedef struct Type8 Type8;
typedef struct Type9 Type9;
typedef struct TypeReq TypeReq;
typedef void (*TypeCb)(Type1 *obj, s32 kind, s32 value);

struct TypeReq {
    u8 pad00[4];
};

struct Type7 {
    u8 pad00[0x10];
    u64 f10;
};

struct Type5 {
    u8 pad00[8];
    s32 (*f8)(Type1 *obj);
    u8 pad0C[4];
    s32 (*f10)(Type1 *obj, s32 kind);
    u8 pad14[0xC];
    s32 f20;
    u8 pad24[0x10];
    s32 f34;
};

struct Type6 {
    u8 pad00[0x54];
    Type5 *f54;
};

struct Type4 {
    u64 f0;
    s32 f8;
    u8 pad0C[0xF4];
    s32 f100;
    u8 pad104[0x58];
    Type7 *f15C;
    u8 pad160[4];
    s32 f164;
    s32 f168;
    s32 f16C;
};

struct Type9 {
    u8 pad00[0xAC];
    Type7 *fAC;
};

struct Type8 {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x18];
    s32 f70;
    u8 pad74[8];
    TypeCb f7C;
};

struct Type1 {
    u8 pad00[4];
    s32 f4;
    Type6 *f8;
    u8 pad0C[4];
    TypeReq *f10;
    TypeReq *f14;
    s32 f18;
    s32 f1C;
    void (*f20)(void *obj);
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[4];
    void *f3C;
    s32 f40;
    u8 pad44[0x10];
    Type4 *f54;
    u8 pad58[4];
    void *f5C;
    u8 pad60[0x50];
    Type9 *fB0;
    u8 padB4[0xC];
    TypeCb fC0;
    u8 padC4[0x18];
    Type8 *fDC;
    void *fE0;
    u8 padE4[0x1C];
    u64 f100;
};

extern void *func_L00_00521390(void);
extern void func_L00_00521358(void *arg0, s32 arg1);
extern void func_L00_0051A3C8(void);
extern s32 *func_0011A1A0(void);
extern s32 func_L00_00502EA0(Type1 *obj);
extern TypeReq *func_L00_00517240(TypeReq *request, TypeReq *head);
extern s32 func_L00_005033F8(Type1 *obj);
extern s32 func_L00_00503FD0(Type1 *obj);
extern s32 func_L00_00504A48(Type1 *obj);
extern s32 func_L00_00504868(Type1 *obj);
extern s32 func_L00_005271D8(Type1 *obj, s32 low, s32 high, void *base, s32 extra);
extern s32 func_L00_005273B0(Type1 *obj, s32 low, s32 high);
extern void *func_L00_00517410(void);
extern s32 func_L00_005174C0(void *block, s32 size);
extern s32 func_L00_004FE4E0(Type1 *obj);
extern s32 func_L00_00501048(Type1 *obj, s32 attach);
extern s32 func_L00_004FE6A0(Type1 *obj);
extern s32 func_L00_00503108(Type1 *obj);
extern s32 func_L00_005037F8(Type1 *obj);
extern s32 func_L00_00504C50(Type1 *obj);
extern s32 func_L00_00504388(Type1 *obj);
extern s32 func_L00_00504410(Type1 *obj);
extern s32 func_L00_005272A8(Type1 *obj, s32 low, s32 high);
extern s32 func_L00_00517148(TypeReq *request, s32 command, s32 option, void *value);
extern void func_L00_00528288(Type1 *obj);
extern void func_L00_00517468(void *block);
extern void func_L00_00501168(Type1 *obj);
extern s32 func_L00_00500AF8(Type1 *obj, s32 arg1);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);
extern s32 func_L00_004F7760(TypeReq *request);
extern void func_L00_004FFFC0(void *obj);

/* Advances the multiplayer connection state installed as dispatch method +0x14. */
s32 func_L00_005026A8(Type1 *obj) {
    TypeCb cb;
    Type4 *inner;
    Type8 *dc;
    void *created;
    s32 cur;
    s32 prev;
    s32 flag;
    s32 c3;
    s32 c1;
    s32 c11a0;
    s32 c11d0;
    s32 next;
    s32 bits;

    flag = 0;
    func_L00_00521358(func_L00_00521390(), 2);
    func_L00_0051A3C8();
    *func_0011A1A0() = 0;
    cb = obj->fC0;
    if (cb == NULL) {
        cb = obj->fDC->f7C;
    }
    obj->f1C += 1;
    c3 = 3;
    cur = obj->f30;
    c11a0 = 0x11A0;
    c1 = 1;
    c11d0 = 0x11D0;

    for (;;) {
        prev = cur;
        switch (cur) {
        case 0x1110:
        case 0x1111:
            obj->f2C = 0;
            cur = func_L00_00502EA0(obj);
            if (cur <= 0) {
                goto out;
            }
            obj->f30 = 0x1120;
            obj->f40 = 0;
            if (obj->f14 != obj->f10) {
                obj->f10 = func_L00_00517240(obj->f14, obj->f10);
            }
            goto da4;

        case 0x1100:
            if (func_L00_00517148(obj->f10, 3, 0, NULL) > 0) {
                obj->f18 = 2;
                if (func_L00_00517148(obj->f10, 0xB, 0, NULL) <= 0) {
                    cur = -1;
                    goto out;
                }
                obj->f18 = c1;
            }
            if (obj->fE0 != NULL) {
                prev = obj->f34;
            }
            inner = obj->f54;
            obj->f30 = inner->f164;
            goto tail;

        case 3:
            inner = obj->f54;
            if ((inner->f0 & 0x10) == 0) {
                func_L00_00528288(obj);
                if (obj->f3C == NULL) {
                    inner = obj->f54;
                } else {
                    func_L00_00517468(obj->f3C);
                    obj->f3C = NULL;
                    inner = obj->f54;
                }
                if ((inner->f0 & 4) != 0) {
                    obj->f40 = 0;
                } else {
                    func_L00_00501168(obj);
                    obj->f40 = 0;
                }
                obj->f28 = 0;
                func_L00_00500AF8(obj, 1);
                dc = obj->fDC;
                if (obj->f5C != NULL) {
                    dc->f70 += 1;
                    dc = obj->fDC;
                }
                dc->f54 += 1;
            }
            obj->f20 = func_L00_004FFFC0;
            cur = 1;
            if (cb != NULL) {
                cb(obj, 0x20, 1);
                goto out;
            }
            goto done;

        case 0x1120:
        case 0x1121:
            cur = func_L00_00503108(obj);
            if (cur <= 0) {
                goto out;
            }
            next = 0x1130;
            if (obj->f5C != NULL) {
                next = c11d0;
            }
            obj->f30 = next;
            goto store_f40;

        case 0x1130:
        case 0x1131:
            inner = obj->f54;
            if ((inner->f15C->f10 & 0x100) == 0) {
                cur = func_L00_005033F8(obj);
                if (cur <= 0) {
                    goto out;
                }
                inner = obj->f54;
            } else {
                flag = 1;
            }
            obj->f40 = 0;
            obj->f30 = 0x1140;
            goto tail;

        case 0x1140:
        case 0x1141:
            cur = func_L00_005037F8(obj);
            if (cur <= 0) {
                goto out;
            }
            obj->f40 = 0;
            obj->f30 = 0x1150;
            if (func_L00_00504C50(obj) != 0) {
                inner = obj->f54;
                goto tail;
            }
            goto fail;

        case 0x1150:
        case 0x1151:
            cur = func_L00_00503FD0(obj);
            if (cur <= 0) {
                goto out;
            }
            obj->f40 = 0;
            obj->f30 = 0x1160;
            goto da4;

        case 0x1160:
        case 0x1161:
            cur = func_L00_00504388(obj);
            if (cur <= 0) {
                goto out;
            }
            inner = obj->f54;
            next = 0x1170;
            if (inner->f16C == 0) {
                next = 0x1180;
            }
            obj->f30 = next;
            obj->f40 = 0;
            goto tail;

        case 0x1170:
        case 0x1171:
        case 0x1172:
            cur = func_L00_00504A48(obj);
            if (cur <= 0) {
                goto out;
            }
            obj->f40 = 0;
            obj->f30 = 0x1180;
            goto da4;

        case 0x1180:
        case 0x1181:
            cur = func_L00_00504410(obj);
            if (cur <= 0) {
                goto out;
            }
            inner = obj->f54;
            if (inner->f16C != c1) {
                obj->f30 = c11a0;
                inner->f100 = 0;
                inner = obj->f54;
            } else {
                obj->f30 = 0x1190;
            }
            obj->f40 = 0;
            goto tail;

        case 0x1190:
        case 0x1191:
            cur = func_L00_00504868(obj);
            if (cur <= 0) {
                goto out;
            }
            inner = obj->f54;
            obj->f30 = c11a0;
            obj->f40 = 0;
            inner->f100 = 0;
            goto da4;

        case 0x11A0:
        case 0x11A1:
            cur = func_L00_005273B0(obj, 0x11A0, 0x11A1);
            if (cur <= 0) {
                goto out;
            }
            obj->f40 = 0;
            obj->f30 = 0x11B0;
            obj->fB0->fAC = obj->f54->f15C;
            if (obj->f8->f54->f8(obj) == 0) {
                goto fail;
            }
            if (obj->f8->f54->f10(obj, 0x12) != 0) {
                inner = obj->f54;
                goto tail;
            }
            goto fail;

        case 0x11B0:
        case 0x11B1:
            cur = func_L00_005271D8(obj, 0x11B0, 0x11B1, &obj->f8->f54->f20, obj->f8->f54->f34);
            if (cur <= 0) {
                goto out;
            }
            if (obj->fE0 != NULL) {
                inner = obj->f54;
            } else {
                obj->f30 = 0x1100;
                inner = obj->f54;
            }
            inner->f0 &= ~4;
            if (obj->f5C != NULL) {
                if (obj->fE0 != NULL) {
                    obj->f30 = c3;
                } else {
                    obj->f54->f164 = c3;
                }
                if ((obj->f100 & 0x400000) == 0) {
                    goto store_f40;
                }
                obj->f30 = c3;
                bits = 4;
            } else {
                if (obj->fE0 != NULL) {
                    obj->f30 = c11d0;
                } else {
                    obj->f54->f164 = c11d0;
                }
                if ((obj->f100 & 0x800000) == 0) {
                    goto store_f40;
                }
                obj->f30 = c3;
                bits = 0x14;
            }
            inner = obj->f54;
            inner->f0 |= bits;
            obj->f54->f8 = 0;
            goto store_f40;

        case 0x11D0:
        case 0x11D1:
            cur = func_L00_005272A8(obj, 0x11D0, 0x11D1);
            if (cur <= 0) {
                goto out;
            }
            if (obj->f5C == NULL) {
                obj->f30 = c3;
            } else {
                obj->f30 = c11a0;
            }
            goto store_f40;

        case 0x3004:
            obj->f28 = c1;
            obj->f30 = 0x1000;
            obj->fDC->f50 += 1;
            /* fall through */
        case 0x1000:
        case 0x1003:
        case 0x4000:
        case 0x5000:
            obj->f24 = 0;
            if (cb != NULL) {
                cb(obj, 0x10, 1);
            }
            obj->f4 = 0x1000;
            if (obj->f3C == NULL) {
                created = func_L00_00517410();
                if (created == NULL) {
                    goto fail;
                }
                if (func_L00_005174C0(created, 0x800) == 0) {
                    cur = -1;
                    goto out;
                }
                obj->f3C = created;
            }
            if (func_L00_004FE4E0(obj) == 0) {
                goto fail;
            }
            if (func_L00_00501048(obj, 0) == 0) {
                cur = -1;
                goto out;
            }
            if (func_L00_004FE6A0(obj) == 0) {
                goto fail;
            }
            obj->f30 = 0x1110;
            obj->fDC->f4C += 1;
            goto store_f40;

        default:
            func_L00_004F89C8(0x14, 0x84, 0xFF, NULL, 0);
            cur = -1;
            goto out;
        }

    store_f40:
        obj->f40 = 0;
    da4:
        inner = obj->f54;
    tail:
        if (inner->f168 != 0) {
            cur = obj->f30;
            goto next;
        }
        if (flag != 0) {
            cur = obj->f30;
            goto next;
        }
        if (obj->fE0 != NULL) {
            obj->f18 = 2;
            cur = func_L00_00517148(obj->f10, 0xB, 0, NULL);
            if (cur > 0) {
                obj->f18 = c1;
            } else if (func_L00_004F7760(obj->f10) == 0) {
                goto out;
            } else {
                obj->f54->f164 = obj->f30;
                obj->f34 = prev;
                obj->f30 = 0x1100;
                goto out;
            }
        }
        cur = obj->f30;
        if (cb != NULL && cur != prev) {
            obj->f30 = prev;
            cb(obj, 0x1001, 1);
            obj->f30 = cur;
        }
    next:
        flag = 0;
    }

fail:
    cur = -1;
out:
    if (cb != NULL) {
        cb(obj, 0x1002, cur);
    }
done:
    obj->f1C -= 1;
    return cur;
}
