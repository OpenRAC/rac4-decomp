#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006AB700 (src/levels/39_multiplayer_menu/L39_006AB098.c, GPL-3.0), the same code in both games. */

extern void *libc_strncpy(void *, const char *, s32);
extern void func_L00_00741910(void *);
typedef struct MpKeyboard { char pad[0x280]; char *buffer; u8 text[0xC8]; s32 length; } MpKeyboard;
/* Gives the keyboard the caller's text buffer: remembers it, copies its text into the edit
   field, refreshes the screen and counts the length in bytes. */
void mp_keyboard_set_buffer(MpKeyboard *keyboard, char *buffer) {
    u8 *cursor;
    keyboard->buffer = buffer;
    libc_strncpy(keyboard->text, buffer, 0xC8);
    func_L00_00741910(keyboard);
    keyboard->length = 0;
    cursor = keyboard->text;
    while (*cursor != 0) {
        cursor++;
        keyboard->length++;
    }
}
