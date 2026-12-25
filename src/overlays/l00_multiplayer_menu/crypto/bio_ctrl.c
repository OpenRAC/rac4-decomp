/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Sends control command cmd to the stream's method, with the callback run before and after.
   Returns 0 for a null stream and -2 if the method has no control hook. */
s32 bio_ctrl(void *bio, s32 cmd, s32 larg, s32 parg) {
    s32 (*callback)(void *, s32, s32, s32, s32, s32);
    s32 ret;
    void *method;

    if (bio == 0) {
        ret = 0;
    } else {
        if (*(void **)((u8 *)bio + 0x0) == 0 || *(void **)((u8 *)*(void **)((u8 *)bio + 0x0) + 0x18) == 0) {
            ERR_put_error(0x20, 0x65, 0x6F, 0, 0);
            ret = -2;
        } else {
            callback = *(s32 (**)(void *, s32, s32, s32, s32, s32))((u8 *)bio + 0x4);
            if (callback != 0) {
                ret = callback(bio, 6, parg, cmd, larg, 1);
                if (ret <= 0) {
                    goto end;
                }
            }
            method = *(void **)((u8 *)bio + 0x0);
            ret = (*(s32 (**)(void *, s32, s32, s32))((u8 *)method + 0x18))(bio, cmd, larg, parg);
            if (callback != 0) {
                ret = callback(bio, 0x86, parg, cmd, larg, ret);
            }
        }
    }
end:
    return ret;
}
