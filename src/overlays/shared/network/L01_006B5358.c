#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_006AE9E8(void *);
extern s32 func_L00_006A99B0(void *);
extern s32 shot_register(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 multiplayer_match_mode;
s32 moby_array = 0;
extern s32 local_client_index[];

/* Resolve the current resource and submit its data to the renderer. */
s32 func_L01_006B5358(s32 *object, s32 value, u8 flags, void *data, s32 arg4, s32 arg5) {
    u32 resolved;
    if (local_client_index[0] < 0) return -1;
    resolved = 0;
    if (multiplayer_match_mode != 1) {
        if (data != 0) resolved = ((s32)data - moby_array) >> 8;
        else resolved = 0xFFFFFFFFU;
    } else {
        s32 *p = (s32 *)func_L00_006A99B0(data);
        if (p != 0) {
            resolved = *p;
        } else {
            p = (s32 *)func_006AE9E8(data);
            if (p != 0) {
                resolved = *p;
            }
        }
    }
    return shot_register(*object, resolved, value, 1, flags, 0, 0, arg4, arg5);
}
