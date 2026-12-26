#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void vu0_dma_send_chain_and_wait(void *);
extern void voice_chat_update(void);
extern s32 D_0010F1E0[];
extern s32 D_001170D0[];
extern u8 online_session_state[];

// Conditional initialization with cleanup
void net_voice_frame_update(void) {
    u8 *s0 = online_session_state;

    if (s0[0x265] != 0) {
        voice_chat_update();
    }

    if (s0[0x225] != 0) {
        vu0_dma_send_chain_and_wait(D_0010F1E0);
        vu0_dma_send_chain_and_wait(D_001170D0);
        s0[0x225] = 0;
    }
}
