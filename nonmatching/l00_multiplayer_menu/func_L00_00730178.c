/* cflags: -mno-split-addresses */
/*
 * BYTES 8/116 (2 words differ). The two prologue operations saving the return address and preserving the argument are exchanged.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00730178 nonmatching/l00_multiplayer_menu/func_L00_00730178.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x274];
    u8 f274;
    u8 pad275[0x112C - 0x275];
    u8 f112C;
} Type1;

typedef struct {
    u8 pad0[0x44];
    void *f44;
} Type2;

extern Type2 *D_002233A4;
extern void func_L00_00770AD8(void *, s32);
extern void func_0015B370(void);
extern s32 func_0015A750(void);
extern void func_L00_0071B478(Type1 *);
extern void func_L00_0071BE80(Type1 *);

/* Update the menu and run the resident update only when both flags are clear. */
void func_L00_00730178(Type1 *menu) {
    void *context = NULL;
    if (D_002233A4 != NULL) {
        context = D_002233A4->f44;
    }
    func_L00_00770AD8(context, 0);
    if (menu->f274 == 0 && menu->f112C == 0) {
        func_0015B370();
        func_0015A750();
    }
    func_L00_0071B478(menu);
    func_L00_0071BE80(menu);
}
