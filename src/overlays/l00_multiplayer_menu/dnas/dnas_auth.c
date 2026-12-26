/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004B3950 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct {
    u8 pad0[0x10688];
    unsigned long flags;
    u8 pad1[0x4];
    s32 unk10694;
    u8 pad2[0x20];
    s32 unk106B8;
    u8 pad3[0xC];
    s32 unk106C8;
    u8 pad4[0x14];
    s32 unk106E0;
    u8 pad5[0x1C];
    s32 unk10700[3];
} DnasSession;

extern s32 dnas_initialized;
extern DnasSession dnas_session;
extern s32 dnas_get_device_mode(void);
extern s32 dnas_device_ready(void);
extern s32 dnas_waiting_for_request(void);
extern void dnas_wake_request(void);
extern void dnas_wake_followup(void);
extern s32 wait_sema(s32);
extern void signal_sema(s32);

/* Starts an authentication pass for `arg`: checks that DNAS is initialized and ready, resets the
   status flags and signals the worker. Returns 0 or a negative DNAS error. */
s32 dnas_auth(s32 arg) {
    DnasSession *session = &dnas_session;
    s32 *request = session->unk10700;
    s32 result;

    if (arg == 0) {
        return -11;
    }
    if (dnas_initialized == 0) {
        return -8;
    }
    result = dnas_get_device_mode();
    if (result > 0) {
        result = dnas_device_ready();
        if (result < 0) {
            return result;
        }
        if (result == 0) {
            return -0x194;
        }
    } else if (result < 0) {
        return result;
    }
    if (dnas_waiting_for_request() == 0) {
        return -3;
    }
    session->unk10694 = arg;
    session->flags = (((session->flags & ~0x3800) | 0x800) & ~0x700);
    result = dnas_get_device_mode();
    if (result > 0) {
        if (!(dnas_session.unk106B8 & 1)) {
            session->flags = (session->flags & ~0xC000) | 0x8000;
        } else {
            session->flags = session->flags & ~0xC000;
        }
    } else if (result != 0) {
        return result;
    } else {
        session->flags = session->flags & ~0xC000;
    }
    session->unk106E0 = 1;
    wait_sema(dnas_session.unk106C8);
    request[0] = 9;
    request[2] = 1;
    signal_sema(dnas_session.unk106C8);
    dnas_wake_request();
    dnas_wake_followup();
    return 0;
}
