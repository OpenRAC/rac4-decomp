#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern s32 func_0077A740(void);
extern s32 func_0077A748(void);
extern s32 func_0077A758(void);
extern s32 func_L00_0069D028(s32, s32);
extern void *mp_unread_message_icon_set(void *arg0);
extern void *mp_unread_message_label_set(void *arg0);
extern s32 mp_screen_start_widgets();
extern void mp_screen_setup_frame(s32 arg0, s32 arg1, u32 arg2);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s8 mp_message_deferred_dispatch_enabled;
extern s8 mp_message_prompt_dispatch_enabled;

typedef void (*VFn)(void *, s32, s32);

// Sets up the part's widgets, clears its counters and raises two flags.
void mp_ladder_screen_enter(u8 *a0) {
    u8 *o;

    mp_screen_setup_frame((s32)a0, 0x31, 0xFFFFFFFF);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 7, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 8, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 6, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 0x1A, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 0x1B, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 0x19, 0);
    mp_screen_start_widgets(a0);
    mp_screen_set_image(a0, 0x47, 1, 0x2E, 0x2D);

    o = *(u8 **)(a0 + 0xB8);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xC0);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xC8);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xD0);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);

    *(s32 *)(a0 + 0x268) = func_0077A740();
    *(s32 *)(a0 + 0x26C) = func_0077A748();
    *(s32 *)(a0 + 0x270) = func_0077A758();

    if (*(s32 *)(a0 + 0xA4) != 0x1D) {
        *(s32 *)(a0 + 0x230) = 0xC;
        *(u8 *)(a0 + 0xBB4A) = 0;
        *(s32 *)(a0 + 0x274) = 0;
        *(s32 *)(a0 + 0x260) = 0;
        *(s32 *)(a0 + 0x264) = 0;
        *(u8 *)(a0 + 0x27C) = 0;
        *(u8 *)(a0 + 0x27D) = 0;
        *(u8 *)(a0 + 0x27E) = 0;
        *(u8 *)(a0 + 0x27F) = 0;
        *(s32 *)(a0 + 0x278) = -1;
        libc_memset(a0 + 0xBB54, 0, 0xF0);
        libc_memset(a0 + 0xBC44, 0, 0x5A);
    }

    o = *(u8 **)(a0 + 0xB0);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xB4);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);

    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_icon_set(*(void **)(a0 + 0xB4));
    mp_unread_message_label_set(*(void **)(a0 + 0xB0));
}
