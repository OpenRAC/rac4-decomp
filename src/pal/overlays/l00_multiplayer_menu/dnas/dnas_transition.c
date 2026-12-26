/* cflags: @ee296 @eeas -O2 -G0 */
/* DNAS state machine. `dnas_auth_worker` is adapted from OpenRAC/rac3-decomp func_L39_004D5BE8;
 * it only matches when the state setter and the two field tests are compiled in the same file. */
#include "pal/l00_random.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x200];
    s32 secure;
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
} DnasRequest;

extern DnasState D_L00_004885B0;
extern DnasRequest dnas_request;
extern void signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 poll_sema(s32);
extern s32 refer_sema_status(s32, SemInfo *);
extern s32 dnas_write_session_header_bytes(u8 *data);
extern void dnas_finish_operation(s32, s32);
extern void dnas_reset_after_abort(void);
extern s32 dnas_is_shutting_down(void);
extern s32 dnas_login_cancel_requested(void);
extern s32 dnas_send_request(s32, s32, s32);
extern s32 dnas_receive_reply_ntsc(s32, s32, s32);

static inline u32 packMode(u32 type)
{
    u32 a = D_L00_004885B0.b10684 << 8;
    u32 b = D_L00_004885B0.b10685 << 4;
    u32 c = D_L00_004885B0.b10686 << 2;
    return ((b | a) & 0x3F0) | ((type << 24) | c);
}

/* Moves the login to the given state after checking that the current state leads there, and
   fills the request block for it. Returns 0, or -1 if the move is not allowed. */
s32 dnas_transition(s32 state, s32 mode, s32 request_value)
{
    DnasRequest *request = &dnas_request;
    s32 status = 0;
    SemInfo info;
    s32 i, type;

    wait_sema(D_L00_004885B0.sema[3]);
    switch (state) {
    case 0:
        status = refer_sema_status(D_L00_004885B0.sema[2], &info);
        if (status < 0)
            goto done;
        for (i = 0; i < info.count; i++)
            poll_sema(D_L00_004885B0.sema[2]);
        status = refer_sema_status(D_L00_004885B0.sema[0], &info);
        if (status < 0)
            goto done;
        for (i = 0; i < info.count; i++)
            poll_sema(D_L00_004885B0.sema[0]);
        if (mode < 0) {
            request->command = 2;
            request->value = 0;
        } else if (mode == 10 || mode == 11) {
            if (mode == 10)
                request->command = 6;
            else if (mode == 11)
                request->command = 7;
            request->value = request_value;
        } else {
            switch (mode) {
            case 4: request->command = 5; type = 1; break;
            case 8: request->command = 5; type = 2; break;
            case 7: request->command = 5; type = 3; break;
            case 13: request->command = 5; type = 4; break;
            default:
                status = -1;
                goto done;
            }
            request->value = packMode(type);
        }
        request->next = 0;
        break;
    case 1:
        if (D_L00_004885B0.state != 0) {
            status = -1;
            goto done;
        }
        break;
    case 2:
        if (D_L00_004885B0.state != 1) {
            status = -1;
            goto done;
        }
        break;
    case 3:
        if (D_L00_004885B0.state != 2) {
            status = -1;
            goto done;
        }
        request->next = 2;
        break;
    case 4:
        if (D_L00_004885B0.state != 3) {
            status = -1;
            goto done;
        }
        break;
    case 5:
        switch (D_L00_004885B0.state) {
        case 4:
            request->next = 3;
            break;
        case 7:
            request->next = 7;
            request->value = packMode(3);
            request->command = 8;
            break;
        default:
            status = -1;
            goto done;
        }
        break;
    case 7:
        if (D_L00_004885B0.state != 5) {
            status = -1;
            goto done;
        }
        request->next = 5;
        break;
    case 12:
        if (D_L00_004885B0.state != 4) {
            status = -1;
            goto done;
        }
        request->next = 3;
        break;
    case 13:
        if (D_L00_004885B0.state != 12) {
            status = -1;
            goto done;
        }
        request->next = 8;
        break;
    case 6:
        if (D_L00_004885B0.state != 4) {
            status = -1;
            goto done;
        }
        request->next = 3;
        break;
    case 8:
        if (D_L00_004885B0.state != 6) {
            status = -1;
            goto done;
        }
        request->next = 4;
        break;
    }
    D_L00_004885B0.state = state;
done:
    signal_sema(D_L00_004885B0.sema[3]);
    return status;
}

static inline s32 compare_config_field(s32 expected, s32 shift) {
    union {
        u16 value;
        u8 bytes[2];
    } data;
    u8 *bytes;
    s32 result;
    u32 i;

    dnas_write_session_header_bytes(data.bytes);
    result = (((u32)data.value >> shift) & 7) == expected;
    bytes = data.bytes;
    for (i = 0; i < 2; i++) {
        bytes[i] = random_byte();
    }
    return result;
}

/* Returns whether bits 11 to 13 of the console configuration equal expected, then overwrites its
   local copy with random bytes. */
s32 dnas_mode_is(s32 expected) {
    return compare_config_field(expected, 11);
}

/* Returns whether bits 8 to 10 of the console configuration equal expected. */
s32 dnas_submode_is(s32 expected) {
    return compare_config_field(expected, 8);
}

/* Thread of the DNAS login: starts the transport on port 443, then loops over the states,
   exchanging messages and publishing errors until the exit flag is set. Returns the start error
   or the close result. */
s32 dnas_auth_worker(void) {
    SemInfo sema_info;
    s32 status;
    s32 error_code;
    s32 i;

    error_code = 0;
    status = ((s32 (*)(void))D_L00_004885B0.fn[0])();
    if (status < 0) {
        D_L00_004885B0.err = status;
        signal_sema(D_L00_004885B0.sema[0]);
        return status;
    }
    status = ((s32 (*)(DnasState *, s32))D_L00_004885B0.fn[7])(&D_L00_004885B0, 0x1BB);
    if (status < 0) {
        D_L00_004885B0.err = status;
        signal_sema(D_L00_004885B0.sema[0]);
        return status;
    }
    status = ((s32 (*)(s32))D_L00_004885B0.fn[8])(1);
    if (status < 0) {
        D_L00_004885B0.err = status;
        signal_sema(D_L00_004885B0.sema[0]);
        return status;
    }
    D_L00_004885B0.secure = 1;
    for (;;) {
        switch ((u32)D_L00_004885B0.state) {
        case 0:
            wait_sema(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E4++;
            signal_sema(D_L00_004885B0.sema[3]);
            if (refer_sema_status(D_L00_004885B0.sema[6], &sema_info) < 0) {
                goto error;
            }
            for (i = 0; i < sema_info.count; i++) {
                poll_sema(D_L00_004885B0.sema[6]);
            }
            signal_sema(D_L00_004885B0.sema[6]);
            signal_sema(D_L00_004885B0.sema[0]);
            wait_sema(D_L00_004885B0.sema[1]);
            wait_sema(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E4--;
            signal_sema(D_L00_004885B0.sema[3]);
            if (dnas_is_shutting_down() > 0) {
                goto exit;
            }
            if (dnas_login_cancel_requested() > 0) {
                dnas_reset_after_abort();
                break;
            }
            if (dnas_transition(1, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 1:
            if (D_L00_004885B0.x10704 == -0x25B) {
                wait_sema(D_L00_004885B0.sema[3]);
                D_L00_004885B0.x10704 = 0;
                signal_sema(D_L00_004885B0.sema[3]);
            }
            error_code = dnas_send_request(0, 0, 0);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            if (dnas_transition(2, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 2:
            error_code = dnas_receive_reply_ntsc(5, 0, 0);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code == -0x6E) {
                if (dnas_transition(0, 4, 0) < 0) {
                    error_code = -0x6B;
                    goto error;
                }
                if (dnas_mode_is(1) > 0) {
                    goto error;
                }
                D_L00_004885B0.b10686 = 1;
                D_L00_004885B0.b10684 = 1;
                D_L00_004885B0.b10685 = 2;
                D_L00_004885B0.x10704 = 0x1000124;
                break;
            }
            if (error_code == -0x6D) {
                D_L00_004885B0.x10688.d &= ~0xC000;
                D_L00_004885B0.state = 0;
                if (dnas_transition(1, 0, 0) < 0) {
                    error_code = -0x6B;
                    goto error;
                }
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            if (dnas_transition(3, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 3:
            if (dnas_mode_is(2) == 0 && dnas_mode_is(3) == 0) {
                error_code = dnas_send_request(1, 0, 0);
                if (dnas_login_cancel_requested() > 0) {
                    error_code = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error_code < 0) {
                    goto error;
                }
            } else {
                error_code = dnas_send_request(1, 0, D_L00_004885B0.x106E0);
                if (dnas_login_cancel_requested() > 0) {
                    error_code = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error_code < 0) {
                    goto error;
                }
            }
            if (dnas_transition(4, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 4:
            if (dnas_mode_is(2) == 0 && dnas_mode_is(3) == 0) {
                error_code = dnas_receive_reply_ntsc(6, 0, 0);
                if (dnas_login_cancel_requested() > 0) {
                    error_code = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error_code < 0) {
                    goto error;
                }
            } else {
                error_code = dnas_receive_reply_ntsc(6, 0, 1);
                if (dnas_login_cancel_requested() > 0) {
                    error_code = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error_code < 0) {
                    goto error;
                }
            }
            if (dnas_mode_is(2) > 0) {
                dnas_finish_operation(0, 0);
                break;
            }
            if (dnas_mode_is(3) > 0) {
                dnas_finish_operation(0, 0);
                break;
            }
            if (dnas_mode_is(4) > 0) {
                if (dnas_transition(5, 0, 0) < 0) {
                    error_code = -0x6B;
                    goto error;
                }
                break;
            }
            if (dnas_mode_is(1) > 0) {
                if (dnas_transition(12, 0, 0) < 0) {
                    error_code = -0x6B;
                    goto error;
                }
                break;
            }
            if (dnas_mode_is(5) > 0) {
                if (dnas_transition(6, 0, 0) < 0) {
                    error_code = -0x6B;
                    goto error;
                }
            }
            break;
        case 5:
            wait_sema(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E8++;
            signal_sema(D_L00_004885B0.sema[3]);
            wait_sema(D_L00_004885B0.sema[2]);
            wait_sema(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x106E8--;
            signal_sema(D_L00_004885B0.sema[3]);
            if (dnas_is_shutting_down() > 0) {
                goto exit;
            }
            if (dnas_login_cancel_requested() > 0) {
                dnas_reset_after_abort();
                break;
            }
            if (dnas_submode_is(2) == 0) {
                break;
            }
            error_code = dnas_send_request(3, D_L00_004885B0.x10690, D_L00_004885B0.x106E0);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            if (dnas_transition(7, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 7:
            error_code = dnas_receive_reply_ntsc(7, D_L00_004885B0.x10690, D_L00_004885B0.x106E0);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            if (D_L00_004885B0.x106E0 > 0) {
                dnas_finish_operation(0, 0);
                break;
            }
            if (dnas_transition(5, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 12:
            error_code = dnas_send_request(8, D_L00_004885B0.x10694, 1);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            if (dnas_transition(13, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 13:
            error_code = dnas_receive_reply_ntsc(13, D_L00_004885B0.x10694, 1);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            dnas_finish_operation(0, 0);
            break;
        case 6:
            error_code = dnas_send_request(2, D_L00_004885B0.x10688.w.hi, 1);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            if (dnas_transition(8, 0, 0) < 0) {
                error_code = -0x6B;
                goto error;
            }
            break;
        case 8:
            error_code = dnas_receive_reply_ntsc(12, D_L00_004885B0.x10688.w.hi, 1);
            if (dnas_login_cancel_requested() > 0) {
                error_code = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error_code < 0) {
                goto error;
            }
            dnas_finish_operation(0, 0);
            break;
        case 10:
        case 11:
            dnas_finish_operation(error_code, 0);
            break;
        case 9:
            break;
        }
        if (D_L00_004885B0.x106F8 != 0) {
            wait_sema(D_L00_004885B0.sema[3]);
            D_L00_004885B0.x10700 = 7;
            D_L00_004885B0.x10704 = -0x25B;
            D_L00_004885B0.x106F8 = 0;
            signal_sema(D_L00_004885B0.sema[3]);
        }
        continue;
    error:
        if ((error_code >= -0x2BB && error_code <= -0x258) || error_code >= -0x63) {
            dnas_transition(11, 0, 0);
        } else {
            if (error_code == -0x6E) {
                error_code = -0x2C0;
            }
            dnas_transition(10, 0, 0);
        }
    }
exit:
    status = ((s32 (*)(void))D_L00_004885B0.fn[5])();
    signal_sema(D_L00_004885B0.sema[4]);
    return status;
}
