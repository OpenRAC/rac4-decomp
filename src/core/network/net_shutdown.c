#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_disconnect_and_wait(void);
extern void net_retained_client_clear(void);
extern void net_clear_connection_status(void);
extern s32 voice_headset_close(void);
extern void voice_thread_destroy(void);
extern void voice_codec_shutdown(s32);
extern s32 dme_shutdown(void);
typedef struct {
    s32 connection_stage;
    s32 unk4;
    s32 connection;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x250 - 0x18];
    u8 is_host;
    u8 unk251;
    u8 pad252[0x1681 - 0x252];
    u8 unk1681;
} OnlineSessionState;
extern OnlineSessionState online_session_state;
extern s32 voice_codec;
/* Shuts online play down: stops the voice chat, frees the codec, closes the connection if one is
   open and resets the connection state. Returns whether the library's final shutdown call
   reported non-zero. */
s32 net_shutdown(void) {
    voice_thread_destroy();
    voice_headset_close();
    voice_codec_shutdown(voice_codec);
    voice_codec = 0;
    net_clear_connection_status();
    net_retained_client_clear();
    if (online_session_state.connection != 0) {
        net_disconnect_and_wait();
        online_session_state.connection = 0;
        online_session_state.unk4 = 1;
        online_session_state.unk14 = 1;
    }
    if (online_session_state.connection_stage >= 4) {
        online_session_state.connection_stage = 3;
    }
    online_session_state.is_host = 0;
    online_session_state.unk251 = 0;
    online_session_state.unk1681 = 0;
    return dme_shutdown() != 0;
}
