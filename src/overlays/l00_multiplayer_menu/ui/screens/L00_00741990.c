#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    char _p0[0x44];
    s32 (*f44)(void *);
} Vt;

typedef struct {
    char _p0[0x58];
    Vt *f58;
} Elem;

typedef struct {
    char _p0[0xAC];
    s32 fAC;
    Elem *keys[0x60];
    s32 selected;
    char _p234[0x265 - 0x234];
    u8 f265;
    u8 f266;
    u8 f267;
    char _p268[0x26C - 0x268];
    s32 f26C;
    char _p270[0x274 - 0x270];
    s16 f274;
    char _p276[0x284 - 0x276];
    u8 text[0xC8];
    s32 length;
} Obj;

extern void libc_memset(void *, s32, s32);
extern void func_L00_007410B8(Obj *);
extern s32 mp_screen_set_selection(Obj *, s32, s32);
extern void func_L00_0071BA48(Obj *, u32);

/* Clears the keyboard: resets the shift and mode state, refreshes the keys and the highlighted
   key's prompt, and empties the edit text. */
void func_L00_00741990(Obj *keyboard) {
    s32 selected;
    Elem *key;

    keyboard->f265 = 0;
    keyboard->f267 = 0;
    keyboard->f274 = 0;
    keyboard->f266 = 1;
    keyboard->f26C = 1;
    func_L00_007410B8(keyboard);
    mp_screen_set_selection(keyboard, -1, 0);
    selected = keyboard->selected;
    if (selected != -1) {
        key = keyboard->keys[selected];
        func_L00_0071BA48(keyboard, key->f58->f44(key));
    } else {
        func_L00_0071BA48(keyboard, -1);
    }
    libc_memset(keyboard->text, 0, 0xC8);
    keyboard->length = 0;
}
