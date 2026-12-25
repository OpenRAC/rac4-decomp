/* cflags: -Os -G8 */
#include "common.h"
#include "names/levels.h"

s32 func_00535988(s32);
void *func_006658C0(s32);
void camera_block_look(s32);
s32 func_L00_005A00F8(void);
s32 camera_scripted_move(void *);
s32 func_L01_00538F40(s32, void *, f32);
extern s32 D_0021E824;
extern s32 D_0021E828;

/* Updates the scripted camera: hands it off or blocks looking as the game mode asks, moves it,
   and when its warp state is set clears byte 0x89 and calls func_L01_00538F40. */
void func_L01_00521910(void *camera) {
    void *vars;

    vars = *(u8 **)((u8 *)camera + 0x70) + 0xE0;
    if (D_0021E824 == 0 && D_0021E828 == 1 && func_L00_005A00F8() != 0) {
        func_00535988(*(s32 *)((u8 *)camera + 0x94));
        return;
    }
    if (D_0021E824 != 1) {
        camera_block_look(*(s32 *)((u8 *)camera + 0x94));
        *(s32 *)((u8 *)func_006658C0(*(s32 *)((u8 *)camera + 0x94)) + 0x3F4) = 2;
    }
    camera_scripted_move(camera);
    if (*(s32 *)((u8 *)vars + 0x40) != 0) {
        *(s8 *)((u8 *)camera + 0x89) = 0;
        func_L01_00538F40(*(s32 *)((u8 *)camera + 0x94), (u8 *)camera + 0x30, 0.5f);
    }
}
