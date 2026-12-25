#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 is_online_game;
extern s32 D_001C2040[];
extern u8 control_layout[];
extern u8 D_00171D38[];
extern s32 current_level;
extern s32 memcard_state[];
extern void func_0045C670(s32, void *);
extern void func_00489C28(s32);
extern void func_001634A8(s32);
extern s32 func_00163808(s32, s32, s32, s32, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_004660F8(s32);
extern void func_00465DF8(s32);

/* Outside `is_online_game` mode 1, reads the default save image from disc and loads it over the game
   state while keeping two settings blocks, sets `current_level` to 1, deselects the save slot and
   drops request bit 0x200. */
void func_004661D8(void) {
    u8 workspace[0x110];
    u8 *buffer_ptr;
    s32 arg;
    s32 image;
    s32 *toc;
    if (is_online_game == 1) {
        return;
    }
    buffer_ptr = workspace + 0x100;
    toc = D_001C2040;
    func_0045C670(toc[0x664 / 4] << 11, buffer_ptr);
    func_00489C28(1);
    func_001634A8(1);
    arg = toc[0x660 / 4] + toc[0x64C / 4];
    func_00163808(0, *(s32 *)buffer_ptr, arg, toc[0x664 / 4], 0, 0, 0);
    image = *(s32 *)buffer_ptr;
    image += *(s32 *)(image + 0x10);
    copy_aligned(workspace, control_layout, 0x28);
    copy_aligned(workspace + 0x30, D_00171D38, 0xC4);
    func_004660F8(image);
    copy_aligned(control_layout, workspace, 0x28);
    copy_aligned(D_00171D38, workspace + 0x30, 0xC4);
    current_level = 1;
    if (memcard_state[0x1E4 / 4] != 0) {
        memcard_state[0x1E4 / 4] = 0;
    }
    if (*(s16 *)((u8 *)memcard_state + 0x18) >= 0) {
        *(s16 *)((u8 *)memcard_state + 0x18) = -1;
    }
    func_00465DF8(7);
}
