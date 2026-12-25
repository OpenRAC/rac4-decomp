#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    u8 pad[0x154];
    s8 f154[0xA4];
} Type1;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern u16 D_00171D3C[];
extern char D_0021F820[];
extern Type1 D_3098F0[];

/* Formats the on/off row for the global setting in D_00171D3C. */
void func_004B5D68(s32 player) {
    Type1 *menu;
    s8 *row_text;
    char *format;
    s32 label;
    s32 enabled;

    menu = &D_3098F0[player];
    enabled = D_00171D3C[0] != 0;
    format = D_0021F820;
    row_text = menu->f154;
    label = text_get(0x234D);
    libc_sprintf(row_text, format, label, text_get((enabled != 0) ? 0x175 : 0x176));
}
