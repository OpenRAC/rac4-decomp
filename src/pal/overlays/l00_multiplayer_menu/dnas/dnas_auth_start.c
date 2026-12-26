/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B3230 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), with the European server names. */
#include "common.h"
#include "dnas.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct {
    u16 flags;             /* 0x00 */
    u16 pad2;
    u8 *request_identifier;              /* 0x04 */
    s32 unk8;
    u8 *unkC;              /* 0x0C */
    s32 version;           /* 0x10 */
} S_004B3230_arg;
typedef struct {
    u32 unk0;
    s32 timeout_priority;
} S_004B3230_opt;
typedef struct {
    u8 host[0x200];        /* 0x000 */
    u8 pad200[0x404 - 0x200];
    s32 unk404;            /* 0x404 */
    u8 pad408[0x410 - 0x408];
    long timeout_ticks;    /* 0x410 */
    s32 auth_thread_id;    /* 0x418 */
    s32 timeout_thread_id; /* 0x41C */
    s32 auth_stack;        /* 0x420 */
    s32 timeout_stack;     /* 0x424 */
    s32 unk428;            /* 0x428 */
    u8 pad42C[0x434 - 0x42C];
    u8 device_buffer[0x10688 - 0x434];
    unsigned long flags;   /* 0x10688 */
    u8 pad10690[0x1069C - 0x10690];
    void *unk1069C;        /* 0x1069C */
    u8 pad106A0[4];
    void *unk106A4;        /* 0x106A4 */
    u8 pad106A8[4];
    void *unk106AC;        /* 0x106AC */
    u8 pad106B0[0x106BC - 0x106B0];
    s32 sema[8];           /* 0x106BC */
    s32 unk106DC;          /* 0x106DC */
    u8 pad106E0[0x10710 - 0x106E0];
    void *unk10710[9];     /* 0x10710 */
    s32 unk10734;          /* 0x10734 */
    s32 unk10738;          /* 0x10738 */
} S;

extern s32 dnas_initialized;
extern S dnas_session;
extern u8 dnas_header_buffer[];
extern u8 dnas_body_buffer[];
extern u8 dnas_send_buffer[];
extern u8 dnas_auth_thread_stack[];
extern char str_sce_dnas2_auth_sema1[];
extern char str_sce_dnas2_auth_sema2[];
extern char str_sce_dnas2_auth_sema3[];
extern char str_sce_dnas2_auth_sema4[];
extern char str_sce_dnas2_auth_sema5[];
extern char str_sce_dnas2_auth_sema6[];
extern char str_sce_dnas2_auth_sema7[];
extern char str_sce_dnas2_auth_sema8[];
extern char str_sce_dnas2_auth_thread2[];
extern char str_sce_dnas2_auth_thread1[];
extern s32 _sce_dnas_malloc_init(void);
extern s32 dnas_save_request_identifier(u8 *);
extern s32 dnas_store_challenge_data_mp_menu(u8 *);
extern long timer_usec_to_bus_clock(u32, s32);
extern s32 dnas_device_init_buffer(void *);
extern s32 dnas_device_init(s32);
extern s32 dnas_init_transport_ops(void **);
extern s32 dnas_create_semaphore(s32, s32, s32);
extern void libc_strncpy(void *, void *, s32);
extern s32 dnas_transition(s32, s32, s32);
extern s32 dnas_start_thread(s32, s32, s32, s32, s32, s32);
extern void dnas_timeout_thread_run(void);
extern void dnas_auth_worker(void);
extern s32 dnas_alloc_aligned(u32, u32);
extern s32 func_00126BE0__pal(s32);
extern void terminate_thread(s32);
extern void func_001269B0__pal(s32);
extern s32 func_00126BB0__pal(s32);
extern void dnas_free(s32);
extern void func_003FB4E0__pal(void);

/* Validate the version and test settings, prepare the arena and start the
 * authentication worker. Options supply an optional timeout thread. Return zero when ready or a
 * negative error. */
s32 dnas_auth_start(s32 config, s32 priority, s32 test_server, s32 test_error, s32 mode, s32 unused, s32 options) {
    S_004B3230_arg *params = (S_004B3230_arg *)config;
    S_004B3230_opt *timeout = (S_004B3230_opt *)options;
    u8 *bytes;
    u32 i;
    s32 ret;
    char *gate;
    char *ts;

    if (test_error > 0 || test_error < -0x41F) {
        return -9;
    }
    if (dnas_initialized > 0) {
        return -7;
    }
    if (params->version != 0x10000) {
        return -5;
    }
    if (_sce_dnas_malloc_init() < 0) {
        ret = -1;
        goto fail;
    }
    bytes = (u8 *)&dnas_session;
    for (i = 0; i <= 0x1073F; i++) {
        bytes[i] = 0;
    }
    /* The two input pointers supply the eight-byte ID and the 64 KiB input block. */
    dnas_save_request_identifier(params->request_identifier);
    dnas_store_challenge_data_mp_menu(params->unkC);
    if (timeout != 0) {
        if (timeout->unk0 > 0xE10) {
            ret = -10;
            goto fail;
        }
        dnas_session.timeout_ticks = timer_usec_to_bus_clock(timeout->unk0, 0);
    }
    dnas_session.unk428 = mode;
    if (mode > 0) {
        ret = dnas_device_init_buffer(dnas_session.device_buffer);
        if (ret < 0) {
            goto fail;
        }
    } else {
        ret = dnas_device_init((s32)dnas_session.device_buffer);
        if (ret < 0) {
            goto fail;
        }
    }
    dnas_session.flags = (dnas_session.flags & ~1) | (params->flags & 1);
    dnas_init_transport_ops(dnas_session.unk10710);
    /* Semaphore 0 reports worker startup. Slot 3 starts unlocked for status updates. */
    dnas_session.sema[0] = dnas_create_semaphore(0, 0xFF, (s32)str_sce_dnas2_auth_sema1);
    if (dnas_session.sema[0] < 0) {
        ret = dnas_session.sema[0];
        goto fail;
    }
    dnas_session.sema[1] = dnas_create_semaphore(0, 0xFF, (s32)str_sce_dnas2_auth_sema2);
    if (dnas_session.sema[1] < 0) {
        ret = dnas_session.sema[1];
        goto fail;
    }
    dnas_session.sema[2] = dnas_create_semaphore(0, 0xFF, (s32)str_sce_dnas2_auth_sema3);
    if (dnas_session.sema[2] < 0) {
        ret = dnas_session.sema[2];
        goto fail;
    }
    dnas_session.sema[3] = dnas_create_semaphore(1, 0xFF, (s32)str_sce_dnas2_auth_sema4);
    if (dnas_session.sema[3] < 0) {
        ret = dnas_session.sema[3];
        goto fail;
    }
    dnas_session.sema[4] = dnas_create_semaphore(0, 0xFF, (s32)str_sce_dnas2_auth_sema5);
    if (dnas_session.sema[4] < 0) {
        ret = dnas_session.sema[4];
        goto fail;
    }
    dnas_session.sema[5] = dnas_create_semaphore(0, 0xFF, (s32)str_sce_dnas2_auth_sema6);
    if (dnas_session.sema[5] < 0) {
        ret = dnas_session.sema[5];
        goto fail;
    }
    dnas_session.sema[6] = dnas_create_semaphore(0, 0xFF, (s32)str_sce_dnas2_auth_sema7);
    if (dnas_session.sema[6] < 0) {
        ret = dnas_session.sema[6];
        goto fail;
    }
    if (timeout != 0) {
        dnas_session.sema[7] = dnas_create_semaphore(0, 0xFF, (s32)str_sce_dnas2_auth_sema8);
    if (dnas_session.sema[7] < 0) {
        ret = dnas_session.sema[7];
        goto fail;
    }
    }
    if (test_server > 0) {
        dnas_session.unk10734 = test_server;
    }
    if (test_error != 0) {
        dnas_session.unk10738 = test_error;
    }
    dnas_session.unk404 = 0;
    DNAS_BEGIN(func_L00_004EF530, 0, func_L00_004F9650);
    gate = DNAS_STRING("gate1.eu.dnas.playstation.org");
    ts = DNAS_STRING("ts01.eu.dnas.playstation.org");
    if (dnas_session.unk10734 > 0) {
        libc_strncpy(dnas_session.host, ts, 0x200);
    } else {
        libc_strncpy(dnas_session.host, gate, 0x200);
    }
    DNAS_END(func_L00_004EF530, 0, func_L00_004F9650);
    ret = -107;
    /* Set the HTTP header, message body and combined send buffers. */
    dnas_session.unk1069C = dnas_header_buffer;
    dnas_session.unk106A4 = dnas_body_buffer;
    dnas_session.unk106AC = dnas_send_buffer;
    if (dnas_transition(0, -1, 0) < 0) {
        goto fail;
    }
    if (timeout != 0) {
        dnas_session.timeout_stack = (s32)dnas_auth_thread_stack;
        dnas_session.timeout_thread_id = dnas_start_thread((s32)dnas_timeout_thread_run, (s32)dnas_auth_thread_stack, 0x1000, timeout->timeout_priority, 0, (s32)str_sce_dnas2_auth_thread2);
    if (dnas_session.timeout_thread_id < 0) {
        ret = dnas_session.timeout_thread_id;
        goto fail;
    }
    }
    if ((dnas_session.auth_stack = dnas_alloc_aligned(0x10, 0x10000)) == 0) {
        ret = -2;
        goto fail;
    }
    dnas_session.auth_thread_id = dnas_start_thread((s32)dnas_auth_worker, dnas_session.auth_stack, 0x10000, priority, 0, (s32)str_sce_dnas2_auth_thread1);
    if (dnas_session.auth_thread_id < 0) {
        ret = dnas_session.auth_thread_id;
        goto fail;
    }
    func_00126BE0__pal(dnas_session.sema[0]);
    if (dnas_session.unk106DC < 0) {
        ret = dnas_session.unk106DC;
        goto fail;
    }
    dnas_initialized = 1;
    return 0;

fail:
    if (dnas_session.auth_thread_id > 0) {
        terminate_thread(dnas_session.auth_thread_id);
        func_001269B0__pal(dnas_session.auth_thread_id);
    }
    if (dnas_session.auth_stack != 0) {
        dnas_free(dnas_session.auth_stack);
    }
    if (dnas_session.sema[0] > 0) func_00126BB0__pal(dnas_session.sema[0]);
    if (dnas_session.sema[1] > 0) func_00126BB0__pal(dnas_session.sema[1]);
    if (dnas_session.sema[2] > 0) func_00126BB0__pal(dnas_session.sema[2]);
    if (dnas_session.sema[3] > 0) func_00126BB0__pal(dnas_session.sema[3]);
    if (dnas_session.sema[4] > 0) func_00126BB0__pal(dnas_session.sema[4]);
    if (dnas_session.sema[5] > 0) func_00126BB0__pal(dnas_session.sema[5]);
    if (dnas_session.sema[6] > 0) func_00126BB0__pal(dnas_session.sema[6]);
    if (timeout != 0) {
        if (dnas_session.timeout_thread_id > 0) {
            terminate_thread(dnas_session.timeout_thread_id);
            func_001269B0__pal(dnas_session.timeout_thread_id);
        }
        if (dnas_session.sema[7] > 0) func_00126BB0__pal(dnas_session.sema[7]);
    }
    func_003FB4E0__pal();
    return ret;
}
