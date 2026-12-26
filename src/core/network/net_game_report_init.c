/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 world_id;
    s32 player_count;
    char name[0x140];
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 game_status;
} Session;

typedef struct {
    u8 pad0[0x490];
    Session session;
} Work;

typedef struct {
    u8 pad0[0x1A6];
    u8 player_count;
} Settings;

extern Work online_session_state;
typedef struct { Settings *settings; s32 f4; } Shared;
extern Shared match_setup;
extern void libc_memset(void *, s32, u32);
extern s32 net_game_get_world_id(void);
extern s32 net_game_get_status(void);
extern void libc_strcpy(char *, char *);

void net_game_report_init(char *name, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13) STACK_ARGS;

/* Fills the session description at offset 0x490 of the network state with the local id, a
   settings byte, the game name and thirteen values from the caller. */
void net_game_report_init(char *name, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13)
{
    libc_memset(&online_session_state.session, 0, sizeof(Session));
    online_session_state.session.world_id = net_game_get_world_id();
    online_session_state.session.player_count = match_setup.settings->player_count;
    libc_strcpy(online_session_state.session.name, name);
    online_session_state.session.f148 = a1;
    online_session_state.session.f14C = a2;
    online_session_state.session.f150 = a3;
    online_session_state.session.f154 = a4;
    online_session_state.session.f158 = a5;
    online_session_state.session.f15C = a6;
    online_session_state.session.f160 = a7;
    online_session_state.session.f164 = a8;
    online_session_state.session.f168 = a9;
    online_session_state.session.f16C = a10;
    online_session_state.session.f170 = a11;
    online_session_state.session.f174 = a12;
    online_session_state.session.f178 = a13;
    online_session_state.session.game_status = net_game_get_status();
}
