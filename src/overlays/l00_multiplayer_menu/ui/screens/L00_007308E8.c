#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    u8 fA0;
    u8 pad1[0x4F];
    u8 fF0;
    u8 padF1[9];
    u8 fFA;
} Screen;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[8];
    s32 f14;
    u8 pad18[0xC];
    s32 f24;
    u8 pad28[0x121];
    char f149[0x4F];
    s32 f198;
    u8 pad19C[0x8C];
    s32 f228;
    u8 pad22C[0x2C];
    s32 f258;
    s32 f25C;
    u8 pad260[0x3D4];
    u8 f634;
    u8 pad635[0x94];
    u8 f6C9;
    u8 pad6CA[0x12E];
    u8 f7F8;
} Session;

s32 D_L00_00220F6C = 0;
extern s32 D_0021DBC0;
extern s32 D_0021DBC4;
extern s32 D_0021DBC8[2];
extern s32 *hero_count_ptr;
extern s32 current_level;
extern void *D_0021DDD8;
extern u8 net_game_settings[];
extern Session online_session_state;
extern u8 main_pad[];
extern char D_L00_00220F70[];
extern void func_001608D0(s32);
extern s32 func_0015A538(void *);
extern s32 func_0015A8B0(void);
extern s32 rand_below(s32);
extern char *libc_strcpy(char *, char *);
extern Screen *match_setup;
extern void func_00161A98(s32);
extern void func_00162760(s32);

/* Resets the menu session's state, copies the session's name to the shared screen block and starts the menu. */
void func_L00_007308E8(void) {
    D_0021DBC0 = D_L00_00220F6C;
    D_0021DBC4 = 0;
    D_0021DBC8[0] = 0;
    D_0021DBC8[1] = 1;
    func_001608D0(D_0021DBC0);
    if (D_0021DBC0 == 2) {
        net_game_settings[0x2F] = 1;
        net_game_settings[0x1F] = 1;
        net_game_settings[0x21] = 1;
    }
    *hero_count_ptr = 1;
    online_session_state.f24 = 10;
    online_session_state.f198 = current_level;
    online_session_state.f258 = 0;
    online_session_state.f25C = 0;
    online_session_state.f228 = 0;
    online_session_state.f6C9 = 0;
    func_0015A538(0);
    func_0015A8B0();
    match_setup->fFA = 0;
    match_setup->fF0 = rand_below(0x16);
    libc_strcpy((char *)match_setup, online_session_state.f149);
    match_setup->fA0 = D_L00_00220F70[0];
    D_0021DDD8 = main_pad;
    func_00161A98(6);
    func_00162760(1);
}
