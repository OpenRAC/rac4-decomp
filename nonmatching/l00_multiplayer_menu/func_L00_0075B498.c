/* Not matching yet: SIZE ours 756 / disc 768 (tools/try_func.py func_L00_0075B498 --diff). Not part of the build. */
#include "common.h"

extern u8 *D_0021DFE8;
extern u8 *D_00220D14;
extern u8 *D_002233A4;
extern u8 D_00172160[];
extern s32 D_0021DE84;
extern u8 D_001DFD70[];
extern u32 D_004EC530[];

extern void func_L00_00719EE8(void);
extern void func_L00_0075B2A0(void);
extern s32 func_L00_0075C8C0(u8 *, s32);
extern s32 func_L00_0075C840(u8 *, s32, s32 *);
extern u8 *func_L00_0075B3A8(u8 *, s32, s32);
extern void func_L00_0075C8F8(u8 *, s32);
extern s32 func_L00_007647B0(s32);
extern void func_L00_0075C9C8(u8 *, s32);
extern s32 func_L00_0075D0E0(u8 *);
extern void func_L00_00719D58(void *, s32 *, s32 *, u8 *, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L00_007700A8(void *, s32, u8 *, s32, s32, s32, u8 *);

/* Takes the input of each of the ten rows of a menu and draws them. Returns 1 if a row was
   picked. */
s32 func_L00_0075B498(u8 *menu) {
    s32 picked = 0;

    if (D_0021DFE8 != 0) {
        u8 *globals;
        s32 hasDraw;
        s32 i;

        if (D_00172160[0x250] != 0) {
            func_L00_0075B2A0();
        }
        if (*(s32 *)(menu + 0x26C) != 0 && *(s32 *)(D_00172160 + 0x694) != 0) {
            *(s32 *)(menu + 0x26C) = 0;
            *(s32 *)(D_00172160 + 0x694) = 0;
        }
        globals = D_00172160;
        hasDraw = func_L00_00719EE8 != 0;
        for (i = 0; i < 10; i++) {
            s32 row;
            s32 column;
            s32 base;
            u8 *entry;
            s32 usable;

            row = func_L00_0075C8C0(menu, i);
            if (row < 0) {
                continue;
            }
            column = -1;
            base = *(s32 *)(menu + 0x230) - 0xA;
            if (func_L00_0075C840(menu, row, &column) == 0) {
                continue;
            }
            entry = func_L00_0075B3A8(menu, column, row);
            if (entry == 0) {
                continue;
            }
            if (column == 0) {
                usable = globals[0x250] ? 0 : 1;
            } else if (column == 1) {
                usable = 1;
            } else {
                usable = 0;
            }
            if (usable && (*(u32 *)(entry + 0x1C4) & 0x20)) {
                if (D_0021DFE8[row + 0x10E] == 6) {
                    func_L00_0075C8F8(menu, row);
                    picked = 1;
                    func_L00_007647B0(0x8E);
                } else {
                    func_L00_0075C9C8(menu, row);
                    picked = 1;
                    func_L00_007647B0(0x8D);
                }
            }
            if ((*(u32 *)(entry + 0x1C4) & 0x40) && column > 0) {
                s32 state;
                s32 text;
                s32 colour;
                s32 flag;
                s32 level;
                u8 *profile;
                u32 mask;

                if (D_0021DFE8[row + 0x10E] >= 6) {
                    func_L00_0075C8F8(menu, row);
                }
                flag = 0;
                if (menu[0x263] != 0) {
                    flag = menu[0x298] ? 0 : 1;
                }
                level = func_L00_0075D0E0(menu);
                colour = D_0021DFE8[row + 0xF0];
                text = D_0021DFE8[row + 0xFA];
                profile = D_001DFD70 + D_0021DE84 * 0x1E0;
                func_L00_00719D58(D_00220D14, &text, &colour, entry, level, flag ? level >= 2 : 0, 1,
                                  (profile[0x40] & D_004EC530[1]) != 0, 0.0f, 0.0f,
                                  (profile[0x40] & D_004EC530[0]) != 0, (u8)hasDraw, 0, 0, 0);
                func_L00_007700A8(*(void **)(D_002233A4 + 0x48), row, D_0021DFE8 + row * 16,
                                  colour, text, D_0021DFE8[row + 0x10E], D_0021DFE8 + (row * 8 + 0xA0));
            }
        }
    }
    return picked;
}
