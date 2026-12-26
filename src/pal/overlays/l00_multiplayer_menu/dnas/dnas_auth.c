/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 command, x04, pending;
} Request;

typedef struct {
    u8 pad0[0x10688];
    u64 flags;
    u8 pad10690[4];
    void *x10694;
    u8 pad10698[0x20];
    u32 options;
    u8 pad106BC[0xC];
    s32 semaphore;
    u8 pad106CC[0x14];
    s32 active;
    u8 pad106E4[0x1C];
    Request request;
} MenuState;

extern MenuState D_L00_004885B0;
extern s32 dnas_initialized_l00;
extern s32 dnas_get_device_mode(void);
extern s32 dnas_device_ready(void);
extern s32 dnas_waiting_for_request(void);
extern void dnas_wake_request(void);
extern void dnas_wake_followup(void);
extern s32 wait_sema(s32);
extern void signal_sema(s32);

/* Starts an authentication pass for `arg`: checks that DNAS is initialized and ready, resets the
   status flags and signals the worker. Returns 0 or a negative DNAS error. */
s32 dnas_auth(void *arg)
{
    MenuState *s = &D_L00_004885B0;
    Request *request = &s->request;
    s32 status;

    if (!arg)
        return -11;
    if (!dnas_initialized_l00)
        return -8;
    status = dnas_get_device_mode();
    if (status > 0) {
        status = dnas_device_ready();
        if (status < 0)
            return status;
        if (!status)
            return -404;
    } else if (status < 0)
        return status;
    if (!dnas_waiting_for_request())
        return -3;

    s->x10694 = arg;
    s->flags = (s->flags & ~0x3800) | 0x800;
    s->flags &= ~0x700;
    status = dnas_get_device_mode();
    if (status > 0) {
        if (!(D_L00_004885B0.options & 1))
            s->flags = (s->flags & ~0xC000) | 0x8000;
        else
            s->flags &= ~0xC000;
    } else if (status != 0) {
        return status;
    } else {
        s->flags &= ~0xC000;
    }
    s->active = 1;
    wait_sema(D_L00_004885B0.semaphore);
    request->command = 9;
    request->pending = 1;
    signal_sema(D_L00_004885B0.semaphore);
    dnas_wake_request();
    dnas_wake_followup();
    return 0;
}
