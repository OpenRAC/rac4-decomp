#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 bytes[0x90];
} Block90;

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24;
} Obj;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x1C - 0xC];
    s32 f1C;
    u8 pad20[0x149 - 0x20];
    u8 f149;
    u8 pad14A[0x251 - 0x14A];
    u8 f251;
    u8 pad252[0x265 - 0x252];
    u8 f265;
    u8 pad266[0x63C - 0x266];
    s16 f63C;
    u8 pad63E[0x644 - 0x63E];
    s32 f644[10];
    u8 pad66C[0x694 - 0x66C];
    s32 f694;
    u8 pad698[0x7F9 - 0x698];
    u8 f7F9[10];
    u8 f803[10][16];
    u8 f8A3[10];
    u8 pad8AD[0x8B0 - 0x8AD];
    s32 f8B0[10];
    u8 f8D8[0xC60];
    u8 pad1538[0x15F0 - 0x1538];
    Block90 f15F0;
    u8 f1680;
    u8 f1681;
} Profile;

extern Profile online_session_state_pal;
extern Block90 net_default_skill_level_thresholds;
extern Obj voice_send_stream;
extern s32 voice_codec;

extern s32 voice_codec_init(void);
extern s32 voice_stream_state_reset(Obj *o);
extern s32 net_lobby_is_connected(void);
extern s32 voice_thread_create(void);
extern void *libc_memset(void *, s32, u32);
extern s32 net_library_start(void);
/* PAL checks v0 from either path through the initialization wrapper (US 0015DD78). */
extern s32 net_register_handlers_and_objects(void);
extern void net_retained_client_set(void);
extern void net_reset_game_data(void);
extern s32 dme_get_local_address_string(s32 arg0);
extern void net_kicked_ids_clear(void);

/* Sets up online play: creates the voice codec and its stream state, clears the per-slot tables
   in the network state, then opens the network library and registers the message handlers.
   Returns 0 on success, 1 on failure. */
s32 net_init(void) {
    s32 i;

    voice_codec = voice_codec_init();
    voice_stream_state_reset(&voice_send_stream);
    if (net_lobby_is_connected() != 0) {
        return 1;
    }
    voice_thread_create();
    online_session_state_pal.f4 = 1;
    online_session_state_pal.f8 = 0;
    online_session_state_pal.f1C = 0;
    online_session_state_pal.f63C = 0;
    online_session_state_pal.f251 = 0;
    online_session_state_pal.f15F0 = net_default_skill_level_thresholds;
    online_session_state_pal.f1680 = 0;
    online_session_state_pal.f1681 = 0;
    for (i = 0; i < 10; i++) {
        online_session_state_pal.f644[i] = -1;
        online_session_state_pal.f7F9[i] = 0;
        online_session_state_pal.f803[i][0] = 0;
        online_session_state_pal.f8A3[i] = 0xFF;
        online_session_state_pal.f8B0[i] = -1;
    }
    online_session_state_pal.f694 = 0;
    libc_memset(online_session_state_pal.f8D8, 0, 0xC60);
    if (net_library_start() != 0) {
        return 1;
    }
    online_session_state_pal.f0 = 4;
    if (net_register_handlers_and_objects() != 0) {
        return 1;
    }
    net_retained_client_set();
    net_reset_game_data();
    dme_get_local_address_string((s32)&online_session_state_pal.f149);
    online_session_state_pal.f265 = 0;
    online_session_state_pal.f0 = 5;
    net_kicked_ids_clear();
    return 0;
}
