#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u64 f0 : 1;
    u64 f1 : 1;
    u64 f2 : 1;
    u64 f3 : 11;
    u64 f4 : 11;
    u64 f5 : 3;
    u64 pad : 4;
    u64 high;
} Hdr;

extern u8 game_settings[];
extern u8 boot_options_byte_format[];
extern u32 progressive_scan;
extern u16 screen_display_offset_x_short;
extern u16 screen_display_offset_y_short;
extern char *libc_strcpy(char *, char *);
extern s32 libc_sprintf(s8 *, s8 *, ...);

/* Packs several settings and two halfwords into a 64-bit value and writes it to 'out' as eight
   formatted bytes (16 characters, probably hex). */
void boot_options_pack(s32 out) {
    Hdr code;
    char text[16];
    u8 *code_bytes;
    u32 i;

    code.f1 = progressive_scan;
    code.f0 = game_settings[0xB3];
    code.f2 = *(u32 *)(game_settings + 8);
    code.f3 = *(u32 *)(game_settings + 0xC);
    code.f4 = *(u32 *)(game_settings + 0x10);
    code.f5 = game_settings[0xBD];
    ((u16 *)((u8 *)&code))[2] = screen_display_offset_x_short;
    ((u16 *)((u8 *)&code))[3] = screen_display_offset_y_short;
    code_bytes = (u8 *)&code;

    for (i = 0; i < 8; i++) {
        libc_sprintf((s8 *)text, (s8 *)boot_options_byte_format, code_bytes[i]);
        libc_strcpy((char *)out, text);
        out += 2;
    }
}
