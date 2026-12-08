/* SIZE ours 520 / disc 492. The draft rederives the rounded address that retail reads from the allocator's return register. */
/* cflags: -mno-split-addresses */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_004F9D38 nonmatching/game/func_004F9D38.c --diff */
#include "common.h"
#include "pal/command_buffer.h"

extern u32 D_00328F00[];
extern f32 D_0021DEDC, D_0021DEF8, D_0021DF2C;
extern s32 D_0021DEE4, D_0021DEF0, D_0021DEF4, D_0021DEC8;
extern s32 D_0021DF20, D_0021DF24, D_0021DF28, D_00221F7C, D_00221F80;
extern s32 D_001DFCF0[];
extern u64 D_0020E300[], D_0020E400[], D_0020F400[];
extern void func_00126E20(s32);
extern void func_004F6498(s32 *, s32);
extern void func_004F9F28(PalCommandCursor *, s32 *);
extern void func_004FA398(PalCommandCursor *, s32 *);
extern void func_004FA838(s32, s32);

f32 D_0021DEE0 = 0;
s32 D_0021DEE8 = 0, D_00221F78 = 0;

/* Initialize the palette and build the three display command sequences. */
void func_004F9D38(void)
{
    s32 end;
    PalCommandCursor cursor;
    s32 count;
    s32 index;

    D_0021DEDC = 1.0f;
    D_0021DEF8 = 2.0f;
    D_0021DF2C = 1.75f;
    end = 0x378000;
    D_0021DEE0 = 1.5f;
    func_004F6498(&end, 0x40000);
    D_0021DEE8 = end - 0x40000;
    end = 0x378000;
    func_004F6498(&end, 0x40000);
    D_0021DEF0 = end - 0x40000;
    func_004F6498(&end, 0x40000);
    D_0021DEF4 = end - 0x40000;

    for (index = 0; index < 256; ++index) {
        s32 entry = (index & 0xE7) | ((index & 8) << 1) | ((index & 16) >> 1);
        D_00328F00[index] = entry < 128 ? 0u : (u32)(entry - 127) << 24;
    }

    func_00126E20(0);
    cursor.pairs = D_0020E300;
    count = 0;
    D_0021DEE4 = D_001DFCF0[1];
    func_004F9F28(&cursor, &count);
    D_0021DF20 = (u8 *)cursor.pairs - (u8 *)D_0020E300;
    D_00221F78 = count;
    cursor.pairs = D_0020E400;
    count = 0;
    func_004FA398(&cursor, &count);
    D_0021DF24 = (u8 *)cursor.pairs - (u8 *)D_0020E400;
    D_00221F7C = count;
    cursor.pairs = D_0020F400;
    count = 0;
    func_004FA838((s32)&cursor, (s32)&count);
    D_0021DEC8 |= 1;
    D_0021DF28 = (u8 *)cursor.pairs - (u8 *)D_0020F400;
    D_00221F80 = count;
}
