#include "common.h"
#include "names/level_00.h"
extern u8 *mp_session;

/* Reply callback for adding a game list filter: ends the wait, stores the status, and on success
   stores the filter id. */
u32 func_L00_00770590(u8 *reply) {
    u8 *list = *(u8 **)(mp_session + 0x44);
    u32 status;
    list[0] = 0;
    status = *(u32 *)(reply + 0x18);
    *(u32 *)(list + 4) = status;
    if (status == 0) {
        status = *(u32 *)(reply + 0x1C);
        *(u32 *)(list + 8) = status;
    }
    return status;
}