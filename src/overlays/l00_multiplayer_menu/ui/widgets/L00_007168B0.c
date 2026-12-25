#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern char *libc_strncpy(char *, char *, s32);
extern void mp_widget_init(void *arg0, void *arg1);

extern s32 D_00220C8C;
extern s32 D_00220C90;
extern s32 D_00220CA4;
extern s32 D_00220CA8;

/* Initializes the base widget, copies the prompt and maximum length, unsets the element handles
   and allows the default character sets. */
/* Initialises a menu object from a settings record and registers its default entries through its vtable. */
void func_L00_007168B0(u8 *field, u8 *desc) {
    s32 v;
    s32 w;
    mp_widget_init(field, desc);
    w = *(s32 *)(desc + 0x40);
    *(s32 *)(field + 0x238) = 0;
    *(s32 *)(field + 0x5C) = w;
    *(s32 *)(field + 0x12C) = -1;
    *(s32 *)(field + 0x130) = -1;
    *(s32 *)(field + 0x134) = -1;
    *(s32 *)(field + 0x138) = -1;
    *(s32 *)(field + 0x13C) = -1;
    *(s32 *)(field + 0x23C) = 0;
    if ((char *)(desc + 0x44) == 0) {
        field[0x60] = 0;
    } else {
        libc_strncpy((char *)(field + 0x60), (char *)(desc + 0x44), 0xC8);
        field[0x127] = 0;
    }
    v = *(s32 *)(desc + 0x10C);
    *(s32 *)(field + 0x128) = v;
    field[0x3D3] = desc[0x110];
    field[0x49C] = desc[0x111];
    if (v >= 0xC8) {
        *(s32 *)(field + 0x128) = 0xC7;
    }
    (*(void (**)(u8 *, s32))(*(u8 **)(field + 0x58) + 0x100))(field, D_00220C8C);
    (*(void (**)(u8 *, s32))(*(u8 **)(field + 0x58) + 0x100))(field, D_00220C90);
    (*(void (**)(u8 *, s32))(*(u8 **)(field + 0x58) + 0x100))(field, D_00220CA4);
    (*(void (**)(u8 *, s32))(*(u8 **)(field + 0x58) + 0x100))(field, D_00220CA8);
    (*(void (**)(u8 *, s32))(*(u8 **)(field + 0x58) + 0xF8))(field, 0x20);
    field[0x240] = 0;
    field[0x49D] = desc[0x112];
}
