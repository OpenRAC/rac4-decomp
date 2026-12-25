#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void func_0015A078(void *);
extern void voice_chat_update(void);
extern s32 D_0010F1E0[];
extern s32 D_001170D0[];
extern u8 online_session_state[];

// Conditional initialization with cleanup
void func_0015BBF8(void) {
    u8 *s0 = online_session_state;

    if (s0[0x265] != 0) {
        voice_chat_update();
    }

    if (s0[0x225] != 0) {
        func_0015A078(D_0010F1E0);
        func_0015A078(D_001170D0);
        s0[0x225] = 0;
    }
}
