#include "common.h"
#include "names/core.h"
#include "names/game_data.h"
extern s32 is_online_game;
extern s32 func_00439578(const void *, u32, u32, void (*)(s32, s32 *), s32 *);
extern void func_004E2440(s32, s32 *);
extern void func_00126E20(s32), func_00161CF0(void);
extern s32 sce_gs_sync_v(s32), func_0015ADA8(void);
extern s32 func_00157F98(void);
/* Starts a transfer of size bytes to the destination and waits for its callback to store a
   result, running the frame services meanwhile. The destination is probably sound memory. */
void func_004F2530(const void *source, s32 *handle, u32 address, u32 size)
{
    *handle = -1;
    func_00439578(source, address, size, func_004E2440, handle);
    do {
        func_00126E20(0);
        sce_gs_sync_v(0);
        func_00157F98();
        if (is_online_game == 1) {
            func_00161CF0();
            func_0015ADA8();
        }
    } while (*handle == -1);
}
