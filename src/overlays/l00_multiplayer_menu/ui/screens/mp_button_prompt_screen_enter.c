#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_0069D318(void *, void *);
extern s32 mp_screen_start_widgets();
extern void mp_screen_push_layer();
extern s32 mp_menu_play_sound(s32 identifier);
extern void *mp_menu_manager;
extern s32 mp_button_prompt_button_table[];

typedef struct { s32 a; s32 b; } Pair;
typedef struct { Pair p[10]; } Blob;

/* Flags the menu object, copies the 0x50-byte table at `mp_button_prompt_button_table`, hands its ten pairs to func_0069D318, then runs the +0x20 update of the children at +0xB0 and +0xB4. */
void mp_button_prompt_screen_enter(u8 *arg0) {
    Blob loc;
    s32 *pa;
    s32 *pb;
    s32 va;
    s32 vb;
    u32 i;
    u8 *obj;

    if (*(u8 *)(arg0 + 0x269) == 0) {
        mp_menu_play_sound(7);
    }
    *(u8 *)((u8 *)mp_menu_manager + 0x114) = 1;
    mp_screen_push_layer(arg0);
    loc = *(Blob *)mp_button_prompt_button_table;
    i = 0;
    pa = (s32 *)&loc;
    pb = (s32 *)&loc + 1;
    do {
        va = *pa;
        pa += 2;
        vb = *pb;
        pb += 2;
        i++;
        func_0069D318((void *)(*(s32 *)(arg0 + 0x240) | va), (void *)vb);
    } while (i < 10);
    obj = *(u8 **)(arg0 + 0xB0);
    ((void (*)(u8 *, s32, s32))*(void **)(*(u8 **)(obj + 0x58) + 0x20))(obj, 2, 0);
    obj = *(u8 **)(arg0 + 0xB4);
    ((void (*)(u8 *, s32, s32))*(void **)(*(u8 **)(obj + 0x58) + 0x20))(obj, 2, 0);
    mp_screen_start_widgets(arg0);
}
