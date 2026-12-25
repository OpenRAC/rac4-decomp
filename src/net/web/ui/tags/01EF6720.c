/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

/* reads five values for the object from func_01EEE12C, storing each one its lookup finds */
extern s32 func_01EEE12C(void);
extern s32 ui_read_float_attribute(s32, void *, void *);
extern s32 func_01EF339C(s32 a,void *b,void *out);
extern void assert_fail(const char *, s32);
extern char D_0019CB38[];
extern char D_0019CB50[];
extern char D_0019CB60[];
extern char D_0019CB70[];
extern char D_0019CB80[];
extern char D_0019CB90[];

/* Reads five settings from the element and stores each one that is present in the page manager. */
void func_01EF6720(s32 *widget) {
    s32 manager;
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;

    manager = func_01EEE12C();
    if (manager == 0) {
        assert_fail(D_0019CB38, 0x82);
    }
    sp0 = 0;
    if (ui_read_float_attribute(*widget, D_0019CB50, &sp0) != 0) {
        *(f32 *)((u8 *)manager + 4) = *(f32 *)&sp0;
    }
    sp4 = 0;
    if (ui_read_float_attribute(*widget, D_0019CB60, &sp4) != 0) {
        *(f32 *)((u8 *)manager + 8) = *(f32 *)&sp4;
    }
    sp8 = 0;
    if (ui_read_float_attribute(*widget, D_0019CB70, &sp8) != 0) {
        *(f32 *)((u8 *)manager + 0xC) = *(f32 *)&sp8;
    }
    spC = 0;
    if (ui_read_float_attribute(*widget, D_0019CB80, &spC) != 0) {
        *(f32 *)((u8 *)manager + 0x10) = *(f32 *)&spC;
    }
    sp10 = 0;
    if (func_01EF339C(*widget, D_0019CB90, &sp10) != 0) {
        *(s32 *)((u8 *)manager + 0x14) = sp10;
    }
}
