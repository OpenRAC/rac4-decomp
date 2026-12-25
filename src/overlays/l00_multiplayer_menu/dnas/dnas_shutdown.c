/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004B3B18 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct {
    u8 pad0[0x410];
    long unk410;           /* 0x410 */
    s32 unk418;            /* 0x418 */
    s32 unk41C;            /* 0x41C */
    s32 unk420;            /* 0x420 */
    u8 pad424[0x106BC - 0x424];
    s32 sema[8];           /* 0x106BC */
    u8 pad106DC[0x106F0 - 0x106DC];
    s32 unk106F0;          /* 0x106F0 */
} S_004B3B18;

extern s32 dnas_initialized;
extern S_004B3B18 dnas_session;
extern s32 func_L00_00508C58(void);
extern s32 dnas_waiting_for_request(void);
extern s32 dnas_waiting_for_followup(void);
extern void dnas_wake_request(void);
extern void dnas_wake_followup(void);
extern void func_L00_005662C8(s32);
extern void dnas_free(s32);
extern s32 dnas_random_menu(void);
extern void func_L00_004F34F8(void);
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);
extern void func_001269F0(s32);
extern void func_001269B0(s32);
extern s32 func_00126BB0(s32);

/* Stops the DNAS workers, deletes the threads and semaphores, frees the arena and overwrites the
   session block with random bytes. Returns 0, or the failing result of a semaphore delete. */
s32 dnas_shutdown(void) {
    u8 *bytes;
    u32 i;
    s32 result;

    func_L00_00508C58();
    if (dnas_initialized != 0 && dnas_session.unk106F0 <= 0) {
        func_00126BE0(dnas_session.sema[6]);
        func_00126BC0(dnas_session.sema[6]);
        if (dnas_waiting_for_request() == 0) {
            return -3;
        }
        dnas_session.unk106F0 = 1;
        if (dnas_waiting_for_request() > 0) {
            dnas_wake_request();
        } else if (dnas_waiting_for_followup() > 0) {
            dnas_wake_followup();
        }
        func_00126BE0(dnas_session.sema[4]);
        if (dnas_session.unk410 != 0) {
            func_001269F0(dnas_session.unk41C);
            func_L00_005662C8(dnas_session.unk41C);
            func_001269B0(dnas_session.unk41C);
            if (dnas_session.sema[7] > 0) {
                func_00126BB0(dnas_session.sema[7]);
            }
        }
        func_001269F0(dnas_session.unk418);
        func_001269B0(dnas_session.unk418);
        if ((result = func_00126BB0(dnas_session.sema[0])) != dnas_session.sema[0]) return result;
        if ((result = func_00126BB0(dnas_session.sema[1])) != dnas_session.sema[1]) return result;
        if ((result = func_00126BB0(dnas_session.sema[2])) != dnas_session.sema[2]) return result;
        if ((result = func_00126BB0(dnas_session.sema[3])) != dnas_session.sema[3]) return result;
        if ((result = func_00126BB0(dnas_session.sema[4])) != dnas_session.sema[4]) return result;
        if ((result = func_00126BB0(dnas_session.sema[5])) != dnas_session.sema[5]) return result;
        if ((result = func_00126BB0(dnas_session.sema[6])) != dnas_session.sema[6]) return result;
        if (dnas_session.unk420 != 0) {
            dnas_free(dnas_session.unk420);
        }
        bytes = (u8 *)&dnas_session;
        for (i = 0; i <= 0x1073F; i++) {
            bytes[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
        func_L00_004F34F8();
        dnas_initialized = 0;
    }
    return 0;
}
