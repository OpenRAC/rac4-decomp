#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* extern declarations from the packet, then the function: mark the D_321B98 block active, run the init calls, and call func_00461E48 when the flag is set. */
extern void func_00461E08(int arg0);
extern void func_00461E48(int arg0);
extern void func_0046D668(void);
extern void func_00497980(s32 arg0);
extern void sound_stop_by_index(s32 arg0, s32 arg1);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 D_321B98[];

/* Puts the skin screen into state 1, stops its counting sound, requests the saved skins again
   and clears the menu window. */
void func_004DB740(void) {
    *(s32 *)D_321B98 = 1;
    func_00497980(6);
    sound_stop_by_index(0x1E, 0);
    func_00461E08(*(s32 *)(D_321B98 + 0x13B4));
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        func_00461E48(*(s32 *)(D_321B98 + 0x13B8));
    }
    func_0046D668();
}
