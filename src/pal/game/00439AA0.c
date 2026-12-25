#include "common.h"
#include "names/pal/core.h"

typedef struct Stream {
    u8 pad0[0x10];
    s32 busy;
} Stream;

typedef struct Track {
    u8 pad[0x1C];
} Track;

extern Stream D_00206E40;
extern Track D_002299A0[16];
extern void snd_queue_command_4c_no_callback(s32, s32, s32, s32, s32, s32, s32);
extern s32 snd_send_sync_command_4c(s32, s32, s32, s32, s32, s32, s32);
extern void func_00157FA8(void);
extern void sce_gs_sync_v(s32);
extern void func_004399C8(Track *);

// Sends command 7 to the 0xBFE87362 sound handler; when asked to wait, polls command 5 until
// the stream stops being busy (up to 300 tries), then resets the 16 tracks.
void func_00439AA0(s32 wait) {
    s32 tries;
    u32 i;

    snd_queue_command_4c_no_callback(0xBFE87362, 7, 0, 0, 0, 0, 0);
    func_00157FA8();
    tries = 300;
    if (wait != 0 && D_00206E40.busy != 0) {
        do {
            sce_gs_sync_v(0);
            tries--;
            D_00206E40.busy = snd_send_sync_command_4c(0xBFE87362, 5, 0, 0, 0, 0, 0);
            if (D_00206E40.busy == 0) {
                break;
            }
        } while (tries != 0);
    }
    for (i = 0; i < 16; i++) {
        func_004399C8(&D_002299A0[i]);
    }
}
