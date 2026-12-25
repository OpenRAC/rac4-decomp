/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_01EE7860(void *, s32);
extern s32 func_01EEE1FC(void);
extern s32 func_01EEED28(u8 *a0);
extern void func_01F08B94(s32);

/* Draws the manager's two pages and overlay, returning through `page_out` the page that accepts
   input, and draws the background when neither page is busy. */
void func_01EEF28C(void *manager, void *page_out, s32 notify) {
    u8 *base = manager;
    s32 *input_page = page_out;
    s32 v;
    v = *(s32 *)(base + 0xA4);
    if (*(s32 *)(v + 0x3A30) != 0) {
        if (*input_page == 0) {
            *input_page = v;
        }
        func_01EE7860(*(void **)(base + 0xA4), 1);
    }
    v = *(s32 *)(base + 0xA8);
    if (*(s32 *)(v + 0x3A30) != 0) {
        *input_page = v;
        func_01EE7860(*(void **)(base + 0xA8), 1);
    }
    if (*(s32 *)(base + 0x30CC) != 0) {
        if (*(s32 *)(base + 0xAC) != 0) {
            func_01F08B94(*(s32 *)(base + 0xAC));
        }
    }
    if (func_01EEED28(base) == 0) {
        s32 obj = func_01EEE1FC();
        ((void (*)(s32, s32, f32, f32, f32, f32, s32))(*(s32 **)obj)[0x98 / 4])(obj, *(s32 *)base, *(f32 *)(base + 4), *(f32 *)(base + 8), *(f32 *)(base + 0xC), *(f32 *)(base + 0x10), *(s32 *)(base + 0x14));
    }
}
