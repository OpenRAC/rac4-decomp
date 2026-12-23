/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
typedef struct {
    u8 pad0[0x200];
    s32 secure;
    u8 pad204[0x10684 - 0x204];
    u8 result_class;
    u8 result_detail;
    u8 result_flags;
    u8 pad10687;
    union {
        u64 d;
        struct {
            s32 lo;
            s32 hi;
        } w;
    } flags;
    s32 tagged_request;
    s32 request;
    u8 pad10698[0x106B4 - 0x10698];
    s32 state;
    s32 mode;
    s32 sema[8];
    s32 err;
    s32 request_flag;
    s32 request_waiters;
    s32 followup_waiters;
    u8 pad106EC[0x106F8 - 0x106EC];
    s32 timed_out;
    s32 pad106FC;
    s32 status_type;
    s32 result;
    u8 pad10708[0x10710 - 0x10708];
    void *transport[9];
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
extern DnasState D_004885B0;
extern Request D_00498CB0;
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_00126BF0(s32);
extern s32 func_00126C10(s32, SemInfo *);
extern s32 func_L00_004F08A0(u8 *data);
extern void func_L00_00511170(s32, s32);
extern void func_L00_00511220(void);
extern s32 func_L00_00511930(void);
extern s32 func_L00_00511940(void);
extern s32 func_L00_00513938(s32, s32, s32);
extern s32 func_L00_005156F8(s32, s32, s32);

/* Pack the last result and type into one request word. */
static inline u32 packMode(u32 type)
{
    u32 a = D_004885B0.result_class << 8;
    u32 b = D_004885B0.result_detail << 4;
    u32 c = D_004885B0.result_flags << 2;
    return ((b | a) & 0x3F0) | ((type << 24) | c);
}

/* Move the login to state and set up the request block for it. Return 0, or a negative value
 * when the current state does not lead there. */
s32 func_L00_00511288(s32 state, s32 mode, s32 value)
{
    Request *r = &D_00498CB0;
    s32 result = 0;
    SemInfo info;
    s32 i, type;

    func_00126BE0(D_004885B0.sema[3]);
    switch (state) {
    case 0:
        result = func_00126C10(D_004885B0.sema[2], &info);
        if (result < 0)
            goto done;
        for (i = 0; i < info.count; i++)
            func_00126BF0(D_004885B0.sema[2]);
        result = func_00126C10(D_004885B0.sema[0], &info);
        if (result < 0)
            goto done;
        for (i = 0; i < info.count; i++)
            func_00126BF0(D_004885B0.sema[0]);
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
        if (D_004885B0.state != 0) {
            result = -1;
            goto done;
        }
        break;
    case 2:
        if (D_004885B0.state != 1) {
            result = -1;
            goto done;
        }
        break;
    case 3:
        if (D_004885B0.state != 2) {
            result = -1;
            goto done;
        }
        r->next = 2;
        break;
    case 4:
        if (D_004885B0.state != 3) {
            result = -1;
            goto done;
        }
        break;
    case 5:
        switch (D_004885B0.state) {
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
        if (D_004885B0.state != 5) {
            result = -1;
            goto done;
        }
        r->next = 5;
        break;
    case 12:
        if (D_004885B0.state != 4) {
            result = -1;
            goto done;
        }
        r->next = 3;
        break;
    case 13:
        if (D_004885B0.state != 12) {
            result = -1;
            goto done;
        }
        r->next = 8;
        break;
    case 6:
        if (D_004885B0.state != 4) {
            result = -1;
            goto done;
        }
        r->next = 3;
        break;
    case 8:
        if (D_004885B0.state != 6) {
            result = -1;
            goto done;
        }
        r->next = 4;
        break;
    }
    D_004885B0.state = state;
done:
    func_00126BC0(D_004885B0.sema[3]);
    return result;
}

extern s32 func_L00_0050CA78(void);

/* Return a random byte. */
static inline u32 random_byte(void) {
    return (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
}

/* Return whether the 3-bit field of the console's configuration at shift is expected. The local
 * copy is overwritten with random bytes. */
static inline s32 compare_config_field(s32 expected, s32 shift) {
    union {
        u16 value;
        u8 bytes[2];
    } data;
    u8 *bytes;
    s32 result;
    u32 i;

    func_L00_004F08A0(data.bytes);
    result = (((u32)data.value >> shift) & 7) == expected;
    bytes = data.bytes;
    for (i = 0; i < 2; i++) {
        bytes[i] = random_byte();
    }
    return result;
}

/* Return whether bits 11 to 13 of the configuration are expected. */
s32 func_L00_00511750(s32 expected) {
    return compare_config_field(expected, 11);
}

/* Return whether bits 8 to 10 of the configuration are expected. */
s32 func_L00_00511840(s32 expected) {
    return compare_config_field(expected, 8);
}

/* Run the DNAS authentication thread: start the transport, then follow the states of the login
 * (wait for a request, exchange messages with the server, publish progress) until the exit flag
 * is set. Return the transport's start error or its close result. */
s32 func_L00_005119E8(void) {
    SemInfo sema;
    s32 ret;
    s32 err;
    s32 i;

    err = 0;
    ret = ((s32 (*)(void))D_004885B0.transport[0])();
    if (ret < 0) {
        D_004885B0.err = ret;
        func_00126BC0(D_004885B0.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(DnasState *, s32))D_004885B0.transport[7])(&D_004885B0, 0x1BB);
    if (ret < 0) {
        D_004885B0.err = ret;
        func_00126BC0(D_004885B0.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(s32))D_004885B0.transport[8])(1);
    if (ret < 0) {
        D_004885B0.err = ret;
        func_00126BC0(D_004885B0.sema[0]);
        return ret;
    }
    D_004885B0.secure = 1;
    for (;;) {
        switch ((u32)D_004885B0.state) {
        case 0:
            func_00126BE0(D_004885B0.sema[3]);
            D_004885B0.request_waiters++;
            func_00126BC0(D_004885B0.sema[3]);
            if (func_00126C10(D_004885B0.sema[6], &sema) < 0) {
                goto error;
            }
            for (i = 0; i < sema.count; i++) {
                func_00126BF0(D_004885B0.sema[6]);
            }
            func_00126BC0(D_004885B0.sema[6]);
            func_00126BC0(D_004885B0.sema[0]);
            func_00126BE0(D_004885B0.sema[1]);
            func_00126BE0(D_004885B0.sema[3]);
            D_004885B0.request_waiters--;
            func_00126BC0(D_004885B0.sema[3]);
            if (func_L00_00511930() > 0) {
                goto exit;
            }
            if (func_L00_00511940() > 0) {
                func_L00_00511220();
                break;
            }
            if (func_L00_00511288(1, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 1:
            if (D_004885B0.result == -0x25B) {
                func_00126BE0(D_004885B0.sema[3]);
                D_004885B0.result = 0;
                func_00126BC0(D_004885B0.sema[3]);
            }
            err = func_L00_00513938(0, 0, 0);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511288(2, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 2:
            err = func_L00_005156F8(5, 0, 0);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err == -0x6E) {
                if (func_L00_00511288(0, 4, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                if (func_L00_00511750(1) > 0) {
                    goto error;
                }
                D_004885B0.result_flags = 1;
                D_004885B0.result_class = 1;
                D_004885B0.result_detail = 2;
                D_004885B0.result = 0x1000124;
                break;
            }
            if (err == -0x6D) {
                D_004885B0.flags.d &= ~0xC000;
                D_004885B0.state = 0;
                if (func_L00_00511288(1, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511288(3, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 3:
            if (func_L00_00511750(2) == 0 && func_L00_00511750(3) == 0) {
                err = func_L00_00513938(1, 0, 0);
                if (func_L00_00511940() > 0) {
                    err = -0x259;
                    func_L00_00511220();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            } else {
                err = func_L00_00513938(1, 0, D_004885B0.request_flag);
                if (func_L00_00511940() > 0) {
                    err = -0x259;
                    func_L00_00511220();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            }
            if (func_L00_00511288(4, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 4:
            if (func_L00_00511750(2) == 0 && func_L00_00511750(3) == 0) {
                err = func_L00_005156F8(6, 0, 0);
                if (func_L00_00511940() > 0) {
                    err = -0x259;
                    func_L00_00511220();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            } else {
                err = func_L00_005156F8(6, 0, 1);
                if (func_L00_00511940() > 0) {
                    err = -0x259;
                    func_L00_00511220();
                    break;
                }
                if (err < 0) {
                    goto error;
                }
            }
            if (func_L00_00511750(2) > 0) {
                func_L00_00511170(0, 0);
                break;
            }
            if (func_L00_00511750(3) > 0) {
                func_L00_00511170(0, 0);
                break;
            }
            if (func_L00_00511750(4) > 0) {
                if (func_L00_00511288(5, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                break;
            }
            if (func_L00_00511750(1) > 0) {
                if (func_L00_00511288(12, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
                break;
            }
            if (func_L00_00511750(5) > 0) {
                if (func_L00_00511288(6, 0, 0) < 0) {
                    err = -0x6B;
                    goto error;
                }
            }
            break;
        case 5:
            func_00126BE0(D_004885B0.sema[3]);
            D_004885B0.followup_waiters++;
            func_00126BC0(D_004885B0.sema[3]);
            func_00126BE0(D_004885B0.sema[2]);
            func_00126BE0(D_004885B0.sema[3]);
            D_004885B0.followup_waiters--;
            func_00126BC0(D_004885B0.sema[3]);
            if (func_L00_00511930() > 0) {
                goto exit;
            }
            if (func_L00_00511940() > 0) {
                func_L00_00511220();
                break;
            }
            if (func_L00_00511840(2) == 0) {
                break;
            }
            err = func_L00_00513938(3, D_004885B0.tagged_request, D_004885B0.request_flag);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511288(7, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 7:
            err = func_L00_005156F8(7, D_004885B0.tagged_request, D_004885B0.request_flag);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (D_004885B0.request_flag > 0) {
                func_L00_00511170(0, 0);
                break;
            }
            if (func_L00_00511288(5, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 12:
            err = func_L00_00513938(8, D_004885B0.request, 1);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511288(13, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 13:
            err = func_L00_005156F8(13, D_004885B0.request, 1);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err < 0) {
                goto error;
            }
            func_L00_00511170(0, 0);
            break;
        case 6:
            err = func_L00_00513938(2, D_004885B0.flags.w.hi, 1);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err < 0) {
                goto error;
            }
            if (func_L00_00511288(8, 0, 0) < 0) {
                err = -0x6B;
                goto error;
            }
            break;
        case 8:
            err = func_L00_005156F8(12, D_004885B0.flags.w.hi, 1);
            if (func_L00_00511940() > 0) {
                err = -0x259;
                func_L00_00511220();
                break;
            }
            if (err < 0) {
                goto error;
            }
            func_L00_00511170(0, 0);
            break;
        case 10:
        case 11:
            func_L00_00511170(err, 0);
            break;
        case 9:
            break;
        }
        if (D_004885B0.timed_out != 0) {
            func_00126BE0(D_004885B0.sema[3]);
            D_004885B0.status_type = 7;
            D_004885B0.result = -0x25B;
            D_004885B0.timed_out = 0;
            func_00126BC0(D_004885B0.sema[3]);
        }
        continue;
    error:
        if ((err >= -0x2BB && err <= -0x258) || err >= -0x63) {
            func_L00_00511288(11, 0, 0);
        } else {
            if (err == -0x6E) {
                err = -0x2C0;
            }
            func_L00_00511288(10, 0, 0);
        }
    }
exit:
    ret = ((s32 (*)(void))D_004885B0.transport[5])();
    func_00126BC0(D_004885B0.sema[4]);
    return ret;
}
