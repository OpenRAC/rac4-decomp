#include "common.h"
#include "names/game.h"

/* Stores func_004A0208's result at offset 8 of the 0x1F8-byte slot of D_3098F0 for the current owner, clears D_0021F7E8 and registers the owner with count 0x16. */
extern void func_00497980(s32 arg0);
extern void func_0049B1A0(s32 param, s32 count);
extern s32 func_004A0208(s32 arg0);
extern s32 gui_context_current(void);
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s8 pad[0x1F8 - 12];
} Slot;
extern Slot D_3098F0[];
s8 D_0021F7E8 = 0;

/* Stores the value from func_004A0208 in the +8 word of the current player's menu record, clears
   D_0021F7E8, pushes menu screen 0x16 and plays menu sound 6. */
void func_004B74F8(void) {
    s32 player = gui_context_current();
    s32 value = func_004A0208(player);
    D_0021F7E8 = 0;
    D_3098F0[player].f8 = value;
    func_0049B1A0(player, 0x16);
    func_00497980(6);
}
