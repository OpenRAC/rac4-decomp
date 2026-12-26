/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004B3B18 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct {
    u8 pad0[0x410];
    long unk410;           /* 0x410 */
    s32 unk418;            /* 0x418 */
    s32 forwarder_thread;  /* 0x41C */
    s32 unk420;            /* 0x420 */
    u8 pad424[0x106BC - 0x424];
    s32 semaphores[8];           /* 0x106BC */
    u8 pad106DC[0x106F0 - 0x106DC];
    s32 unk106F0;          /* 0x106F0 */
} DnasSession;

extern s32 dnas_initialized;
extern DnasSession dnas_session;
extern s32 dnas_device_shutdown(void);
extern s32 dnas_waiting_for_request(void);
extern s32 dnas_waiting_for_followup(void);
extern void dnas_wake_request(void);
extern void dnas_wake_followup(void);
extern void net_contexts_release_forward(s32);
extern void dnas_free(s32);
extern s32 dnas_random_menu(void);
extern void dnas_release_shared(void);
extern s32 wait_sema(s32);
extern void signal_sema(s32);
extern void terminate_thread(s32);
extern void delete_thread(s32);
extern s32 delete_sema(s32);

/* Stops the DNAS workers, deletes the threads and semaphores, frees the arena and overwrites the
   session block with random bytes. Returns 0, or the failing result of a semaphore delete. */
s32 dnas_shutdown(void) {
    u8 *bytes;
    u32 i;
    s32 result;

    dnas_device_shutdown();
    if (dnas_initialized != 0 && dnas_session.unk106F0 <= 0) {
        wait_sema(dnas_session.semaphores[6]);
        signal_sema(dnas_session.semaphores[6]);
        if (dnas_waiting_for_request() == 0) {
            return -3;
        }
        dnas_session.unk106F0 = 1;
        if (dnas_waiting_for_request() > 0) {
            dnas_wake_request();
        } else if (dnas_waiting_for_followup() > 0) {
            dnas_wake_followup();
        }
        wait_sema(dnas_session.semaphores[4]);
        if (dnas_session.unk410 != 0) {
            terminate_thread(dnas_session.forwarder_thread);
            net_contexts_release_forward(dnas_session.forwarder_thread);
            delete_thread(dnas_session.forwarder_thread);
            if (dnas_session.semaphores[7] > 0) {
                delete_sema(dnas_session.semaphores[7]);
            }
        }
        terminate_thread(dnas_session.unk418);
        delete_thread(dnas_session.unk418);
        if ((result = delete_sema(dnas_session.semaphores[0])) != dnas_session.semaphores[0]) return result;
        if ((result = delete_sema(dnas_session.semaphores[1])) != dnas_session.semaphores[1]) return result;
        if ((result = delete_sema(dnas_session.semaphores[2])) != dnas_session.semaphores[2]) return result;
        if ((result = delete_sema(dnas_session.semaphores[3])) != dnas_session.semaphores[3]) return result;
        if ((result = delete_sema(dnas_session.semaphores[4])) != dnas_session.semaphores[4]) return result;
        if ((result = delete_sema(dnas_session.semaphores[5])) != dnas_session.semaphores[5]) return result;
        if ((result = delete_sema(dnas_session.semaphores[6])) != dnas_session.semaphores[6]) return result;
        if (dnas_session.unk420 != 0) {
            dnas_free(dnas_session.unk420);
        }
        bytes = (u8 *)&dnas_session;
        for (i = 0; i <= 0x1073F; i++) {
            bytes[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
        dnas_release_shared();
        dnas_initialized = 0;
    }
    return 0;
}
