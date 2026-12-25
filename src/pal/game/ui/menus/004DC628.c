#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern void func_004985F0(s32);
extern void sound_stop_by_index(s32, s32);
extern void func_00462648(s32);
extern void func_00462688(s32);
extern void func_0046DF48(void);
extern u8 D_00321B98[];
extern s32 is_online_game;
extern s32 D_0021EE58;

// Sets the first word of D_00321B98 to 1, runs func_004985F0(6), `sound_stop_by_index`(30, 0) and
// func_00462648 on its +0x13B4 word (and func_00462688 on +0x13B8 when `is_online_game` is 0 and
// D_0021EE58 is 1), clears its byte at +0x13A4 and runs func_0046DF48.
void func_004DC628(void) {
    *(s32 *)D_00321B98 = 1;
    func_004985F0(6);
    sound_stop_by_index(0x1E, 0);
    func_00462648(*(s32 *)(D_00321B98 + 0x13B4));
    if (is_online_game == 0 && D_0021EE58 == 1) {
        func_00462688(*(s32 *)(D_00321B98 + 0x13B8));
    }
    D_00321B98[0x13A4] = 0;
    func_0046DF48();
}
