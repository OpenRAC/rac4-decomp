/* cflags: -O1 -G8 -fschedule-insns -fschedule-insns2 */
#include "vu0.h"

extern u8 *D_L00_002233A4;
extern void func_L00_00770AD8(s32, s32);
extern void func_0015B370(void);
extern s32 func_0015A750(void);
extern void func_L00_0071B478(u8 *);
extern void func_L00_0071BE80(u8 *);

/* Runs when the lobby list screen closes: removes the list callback and, unless the player is
   quitting online play or joining an entry, calls two shutdown routines before the base close
   steps. */
void func_L00_00730178(u8 *menu) {
    s32 game_list;
    u8 *session;
    s32 session_list;

    session = D_L00_002233A4;
    if (session != 0) {
        session_list = *(s32 *)(session + 0x44);
        game_list = session_list;
    } else {
        game_list = 0;
    }
    func_L00_00770AD8(game_list, 0);
    if (*(u8 *)(menu + 0x274) == 0) {
        if (*(u8 *)(menu + 0x112C) == 0) {
            func_0015B370();
            func_0015A750();
        }
    }
    func_L00_0071B478(menu);
    func_L00_0071BE80(menu);
}
