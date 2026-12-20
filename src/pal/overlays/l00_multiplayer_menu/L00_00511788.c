/* cflags: @ee296 @eeas -O2 -G0 */
/* DNAS state machine. func_L00_00511EE8 is adapted from OpenRAC/rac3-decomp func_L39_004D5BE8;
 * it only matches when the state setter and the two field tests are compiled in the same file. */
#include "pal/l00_random.h"

typedef struct {
    u8 pad0[0x200];
    s32 x200;
    u8 pad204[0x10684 - 0x204];
    u8 b10684;
    u8 b10685;
    u8 b10686;
    u8 pad10687;
    union {
        u64 d;
        struct {
            s32 lo;
            s32 hi;
        } w;
    } x10688;
    s32 x10690;
    s32 x10694;
    u8 pad10698[0x106B4 - 0x10698];
    s32 state;
    s32 mode;
    s32 sema[8];
    s32 err;
    s32 x106E0;
    s32 x106E4;
    s32 x106E8;
    u8 pad106EC[0x106F8 - 0x106EC];
    s32 x106F8;
    s32 pad106FC;
    s32 x10700;
    s32 x10704;
    u8 pad10708[0x10710 - 0x10708];
    void *fn[9];
} DnasState;

typedef struct {
    s32 count;
    s32 maxCount;
    s32 initCount;
    s32 waitThreads;
    s32 attr;
    u32 option;
} SemInfo;

typedef struct {
    s32 command;
    u32 value;
    s32 next;
} Request;

extern DnasState D_L00_004885B0;
extern Request D_L00_00498CB0;
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_00126BF0(s32);
extern s32 func_00126C10(s32, SemInfo *);
extern s32 func_L00_004F0DA0(u8 *data);
extern void func_L00_00511670(s32, s32);
extern void func_L00_00511720(void);
extern s32 func_L00_00511930(void);
extern s32 func_L00_00511E40(void);
extern s32 func_L00_00513938(s32, s32, s32);
extern s32 func_L00_005156F8(s32, s32, s32);

static inline u32 packMode(u32 type)
{
    u32 a = D_L00_004885B0.b10684 << 8;
    u32 b = D_L00_004885B0.b10685 << 4;
    u32 c = D_L00_004885B0.b10686 << 2;
    return ((b | a) & 0x3F0) | ((type << 24) | c);
}

s32 func_L00_00511788(s32 state, s32 mode, s32 value)
{
    Request *r = &D_L00_00498CB0;
    s32 result = 0;
    SemInfo info;
    s32 i, type;

    func_00126BE0(D_L00_004885B0.sema[3]);
    switch (state) {
    case 0:
        result = func_00126C10(D_L00_004885B0.sema[2], &info);
        if (result < 0)
            goto done;
        for (i = 0; i < info.count; i++)
            func_00126BF0(D_L00_004885B0.sema[2]);
        result = func_00126C10(D_L00_004885B0.sema[0], &info);
        if (result < 0)
            goto done;
        for (i = 0; i < info.count; i++)
            func_00126BF0(D_L00_004885B0.sema[0]);
        if (mode < 0) {
            r->command = 2;
            r->value = 0;
        } else if (mode == 10 || mode == 11) {
            if (mode == 10)
                r->command = 6;
            else if (mode == 11)
                r->command = 7;
            r->value = value;
        } else {
            switch (mode) {
            case 4: r->command = 5; type = 1; break;
            case 8: r->command = 5; type = 2; break;
            case 7: r->command = 5; type = 3; break;
            case 13: r->command = 5; type = 4; break;
            default:
                result = -1;
                goto done;
            }
            r->value = packMode(type);
        }
        r->next = 0;
        break;
    case 1:
        if (D_L00_004885B0.state != 0) {
            result = -1;
            goto done;
        }
        break;
    case 2:
        if (D_L00_004885B0.state != 1) {
            result = -1;
            goto done;
        }
        break;
    case 3:
        if (D_L00_004885B0.state != 2) {
            result = -1;
            goto done;
        }
        r->next = 2;
        break;
    case 4:
        if (D_L00_004885B0.state != 3) {
            result = -1;
            goto done;
        }
        break;
    case 5:
        switch (D_L00_004885B0.state) {
        case 4:
            r->next = 3;
            break;
        case 7:
            r->next = 7;
            r->value = packMode(3);
            r->command = 8;
            break;
        default:
            result = -1;
            goto done;
        }
        break;
    case 7:
        if (D_L00_004885B0.state != 5) {
            result = -1;
            goto done;
        }
        r->next = 5;
        break;
    case 12:
        if (D_L00_004885B0.state != 4) {
            result = -1;
            goto done;
        }
        r->next = 3;
        break;
    case 13:
        if (D_L00_004885B0.state != 12) {
            result = -1;
            goto done;
        }
        r->next = 8;
        break;
    case 6:
        if (D_L00_004885B0.state != 4) {
            result = -1;
            goto done;
        }
        r->next = 3;
        break;
    case 8:
        if (D_L00_004885B0.state != 6) {
            result = -1;
            goto done;
        }
        r->next = 4;
        break;
    }
    D_L00_004885B0.state = state;
done:
    func_00126BC0(D_L00_004885B0.sema[3]);
    return result;
}

static inline s32 compare_config_field(s32 expected, s32 shift) {
    union {
        u16 value;
        u8 bytes[2];
    } data;
    u8 *bytes;
    s32 result;
    u32 i;

    func_L00_004F0DA0(data.bytes);
    result = (((u32)data.value >> shift) & 7) == expected;
    bytes = data.bytes;
    for (i = 0; i < 2; i++) {
        bytes[i] = random_byte();
    }
    return result;
}

s32 func_L00_00511C50(s32 expected) {
    return compare_config_field(expected, 11);
}

s32 func_L00_00511D40(s32 expected) {
    return compare_config_field(expected, 8);
}

s32 func_L00_00511EE8(void) {
    SemInfo sema;
    s32 ret;
    s32 err;
    s32 i;

    err = 0;
    ret = ((s32 (*)(void))D_L00_004885B0.fn[0])();
    if (ret < 0) {
        D_L00_004885B0.err = ret;
        func_00126BC0(D_L00_004885B0.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(DnasState *, s32))D_L00_004885B0.fn[7])(&D_L00_004885B0, 0x1BB);
    if (ret < 0) {
        D_L00_004885B0.err = ret;
        func_00126BC0(D_L00_004885B0.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(s32))D_L00_004885B0.fn[8])(1);
    if (ret < 0) {
        D_L00_004885B0.err = ret;
        func_00126BC0(D_L00_004885B0.sema[0]);
        return ret;
    }
    D_L00_004885B0.x200 = 1;
    for (;;) {
        switch ((u32)D_L00_004885B0.state) {
        case 0:
            func_00126BE0(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E4++;
            func_00126BC0(D_L00_004885B0.sema[3]);
            if (func_00126C10(D_L00_004885B0.sema[6], &sema) < 0) {
                goto error;
            }
            for (i = 0; i < sema.count; i++) {
                func_00126BF0(D_L00_004885B0.sema[6]);
            }
            func_00126BC0(D_L00_004885B0.sema[6]);
            func_00126BC0(D_L00_004885B0.sema[0]);
            func_00126BE0(D_L00_004885B0.sema[1]);
            func_00126BE0(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E4--;
            func_00126BC0(D_L00_004885B0.sema[3]);
            if (func_L00_00511930() > 0) {
                goto exit;
            }
            if (func_L00_00511E40() > 0) {
                func_L00_00511720();
                break;
            }
            if (func_L00_00511788(1, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 1:
            if (D_L00_004885B0.x10704 == -0x25B) {
                func_00126BE0(D_L00_004885B0.sema[3]);
                D_L00_004885B0.x10704 = 0;
                func_00126BC0(D_L00_004885B0.sema[3]);
            }
            err = func_L00_00513938(0, 0, 0);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511788(2, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 2:
            err = func_L00_005156F8(5, 0, 0);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err == -0x6E) {
                if (func_L00_00511788(0, 4, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                if (func_L00_00511C50(1) > 0) {
                    goto error;
                }
                D_L00_004885B0.b10686 = 1;
                D_L00_004885B0.b10684 = 1;
                D_L00_004885B0.b10685 = 2;
                D_L00_004885B0.x10704 = 0x1000124;
                break;
            }
            if (err == -0x6D) {
                D_L00_004885B0.x10688.d &= ~0xC000;
                D_L00_004885B0.state = 0;
                if (func_L00_00511788(1, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511788(3, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 3:
            if (func_L00_00511C50(2) == 0 && func_L00_00511C50(3) == 0) {
                err = func_L00_00513938(1, 0, 0);
                if (func_L00_00511E40() > 0) {
                    err = -0x259;
                    func_L00_00511720();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            } else {
                err = func_L00_00513938(1, 0, D_L00_004885B0.x106E0);
                if (func_L00_00511E40() > 0) {
                    err = -0x259;
                    func_L00_00511720();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            }
            if (func_L00_00511788(4, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 4:
            if (func_L00_00511C50(2) == 0 && func_L00_00511C50(3) == 0) {
                err = func_L00_005156F8(6, 0, 0);
                if (func_L00_00511E40() > 0) {
                    err = -0x259;
                    func_L00_00511720();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            } else {
                err = func_L00_005156F8(6, 0, 1);
                if (func_L00_00511E40() > 0) {
                    err = -0x259;
                    func_L00_00511720();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            }
            if (func_L00_00511C50(2) > 0) {
                func_L00_00511670(0, 0);
                break;
            }
            if (func_L00_00511C50(3) > 0) {
                func_L00_00511670(0, 0);
                break;
            }
            if (func_L00_00511C50(4) > 0) {
                if (func_L00_00511788(5, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                break;
            }
            if (func_L00_00511C50(1) > 0) {
                if (func_L00_00511788(12, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                break;
            }
            if (func_L00_00511C50(5) > 0) {
                if (func_L00_00511788(6, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
            }
            break;
        case 5:
            func_00126BE0(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E8++;
            func_00126BC0(D_L00_004885B0.sema[3]);
            func_00126BE0(D_L00_004885B0.sema[2]);
            func_00126BE0(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E8--;
            func_00126BC0(D_L00_004885B0.sema[3]);
            if (func_L00_00511930() > 0) {
                goto exit;
            }
            if (func_L00_00511E40() > 0) {
                func_L00_00511720();
                break;
            }
            if (func_L00_00511D40(2) == 0) {
                break;
            }
            err = func_L00_00513938(3, D_L00_004885B0.x10690, D_L00_004885B0.x106E0);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511788(7, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 7:
            err = func_L00_005156F8(7, D_L00_004885B0.x10690, D_L00_004885B0.x106E0);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (D_L00_004885B0.x106E0 > 0) {
                func_L00_00511670(0, 0);
                break;
            }
            if (func_L00_00511788(5, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 12:
            err = func_L00_00513938(8, D_L00_004885B0.x10694, 1);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511788(13, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 13:
            err = func_L00_005156F8(13, D_L00_004885B0.x10694, 1);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err < 0) {
                goto error;
            }
            func_L00_00511670(0, 0);
            break;
        case 6:
            err = func_L00_00513938(2, D_L00_004885B0.x10688.w.hi, 1);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511788(8, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 8:
            err = func_L00_005156F8(12, D_L00_004885B0.x10688.w.hi, 1);
            if (func_L00_00511E40() > 0) {
                err = -0x259;
                func_L00_00511720();
                break;
            }
            if (err < 0) {
                goto error;
            }
            func_L00_00511670(0, 0);
            break;
        case 10:
        case 11:
            func_L00_00511670(err, 0);
            break;
        case 9:
            break;
        }
        if (D_L00_004885B0.x106F8 != 0) {
            func_00126BE0(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x10700 = 7;
            D_L00_004885B0.x10704 = -0x25B;
            D_L00_004885B0.x106F8 = 0;
            func_00126BC0(D_L00_004885B0.sema[3]);
        }
        continue;
    error:
        if ((err >= -0x2BB && err <= -0x258) || err >= -0x63) {
            func_L00_00511788(11, 0, 0);
        } else {
            if (err == -0x6E) {
                err = -0x2C0;
            }
            func_L00_00511788(10, 0, 0);
        }
    }
exit:
    ret = ((s32 (*)(void))D_L00_004885B0.fn[5])();
    func_00126BC0(D_L00_004885B0.sema[4]);
    return ret;
}
