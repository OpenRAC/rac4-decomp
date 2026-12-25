/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123080 (NTSC-U func_00123080, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; } Type1;
extern s32 fs_call_sema[];
extern u8 D_001930A8[];
extern s32 func_00126BA0(void *);
/* Creates the semaphore that serializes file RPC calls on first use. */
void fs_call_sema_init(void) {
    Type1 sema_param;
    if (fs_call_sema[0] == -1) {
        sema_param.f8 = 1;
        sema_param.f4 = 1;
        sema_param.f14 = D_001930A8;
        fs_call_sema[0] = func_00126BA0(&sema_param);
    }
}
