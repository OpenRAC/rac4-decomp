#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 data[0x90];
} Struct90_15D818;

typedef struct {
    u8 f0;
    u8 pad1[0xF];
} SlotRecord16;

typedef struct {
    s32 connection_stage;
    s32 f4;
    s32 connection;
    u8 padC[0x10];
    s32 client_count;
    u8 pad20[0x149 - 0x20];
    u8 local_address;
    u8 pad14A[0x251 - 0x14A];
    u8 f251;
    u8 pad252[0x265 - 0x252];
    u8 f265;
    u8 pad266[0x63C - 0x266];
    s16 f63C;
    u8 pad63E[6];
    s32 f644[10];
    u8 pad66C[0x694 - 0x66C];
    s32 f694;
    u8 pad698[0x7F9 - 0x698];
    u8 f7F9[10];
    SlotRecord16 f803[10];
    u8 f8A3[10];
    u8 pad8AD[3];
    s32 f8B0[10];
    u8 f8D8[0xC60];
    u8 pad1538[0x15F0 - 0x1538];
    Struct90_15D818 f15F0;
    u8 f1680;
    u8 f1681;
} OnlineSessionState;

extern s32 voice_codec;
extern u8 voice_send_stream[];
extern Struct90_15D818 net_default_skill_level_thresholds;
extern OnlineSessionState online_session_state;

s32 voice_codec_init(void);
void voice_stream_state_reset(void *);
s32 net_headset_init(void);
s32 voice_thread_create(void);
void *libc_memset(void *, s32, s32);
s32 net_library_start(void);
s32 net_register_handlers_and_objects(void);
void net_retained_client_clear(void);
void net_reset_game_data(void);
s32 dme_get_local_address_string(void *);
void net_kicked_ids_clear(void);

/* Sets up online play: creates the voice codec and its stream state, clears the per-slot tables
   in the network state, then opens the network library and registers the message handlers.
   Returns 0 on success, 1 on failure. */
s32 net_init(void) {
    s32 i;
    voice_codec = voice_codec_init();
    voice_stream_state_reset(voice_send_stream);
    if (net_headset_init() != 0) {
        return 1;
    }
    voice_thread_create();
    online_session_state.f4 = 1;
    online_session_state.connection = 0;
    online_session_state.client_count = 0;
    online_session_state.f63C = 0;
    online_session_state.f251 = 0;
    online_session_state.f15F0 = net_default_skill_level_thresholds;
    online_session_state.f1680 = 0;
    online_session_state.f1681 = 0;
    for (i = 0; i < 10; i++) {
        online_session_state.f644[i] = -1;
        online_session_state.f7F9[i] = 0;
        online_session_state.f803[i].f0 = 0;
        online_session_state.f8A3[i] = 0xFF;
        online_session_state.f8B0[i] = -1;
    }
    online_session_state.f694 = 0;
    libc_memset(online_session_state.f8D8, 0, 0xC60);
    if (net_library_start() == 0) {
        online_session_state.connection_stage = 4;
        if (net_register_handlers_and_objects() == 0) {
            net_retained_client_clear();
            net_reset_game_data();
            dme_get_local_address_string(&online_session_state.local_address);
            online_session_state.f265 = 0;
            online_session_state.connection_stage = 5;
            net_kicked_ids_clear();
            return 0;
        }
    }
    return 1;
}
