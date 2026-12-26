/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *func_00517808(void);
extern s32 crypto_lock();
extern void lh_free(void *arg0);
extern s32 lh_delete(void *arg0, void *arg1);
extern s64 crypto_thread_id(void);
extern void err_state_free(s32 arg0);
extern s32 str_err_c_3[];

/* Passes a key to the child at the object's 0x8, releasing the child when its 0x30 field is zero. */
void err_remove_state(s64 arg0)
{
    u8 *obj;
    s32 temp_s0;
    s64 buf[50];

    obj = func_00517808();
    if (*(void **)(obj + 8) != 0) {
        if (arg0 == 0) {
            arg0 = crypto_thread_id();
        }
        buf[0] = arg0;
        crypto_lock(9, 1, str_err_c_3, 0x27C);
        temp_s0 = lh_delete(*(void **)(obj + 8), buf);
        if (*(s64 *)((u8 *)*(void **)(obj + 8) + 0x30) == 0) {
            lh_free(*(void **)(obj + 8));
            *(void **)(obj + 8) = 0;
        }
        crypto_lock(0xA, 1, str_err_c_3, 0x28E);
        if (temp_s0 != 0) {
            err_state_free(temp_s0);
        }
    }
}
