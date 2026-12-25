#include "common.h"
#include "ee_color.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    int image;
    char text[64];
    /* The sixth dot can be followed by a write at index 7. */
    char dots[8];
} Screen;
extern Screen D_00328990;
extern int D_001DFD74[], frame_counter;
extern s32 screen_info[];
extern char D_00220A40[], D_00220A48[];
extern int func_004E7E58(int, int, int, int);
extern void func_004492A8(int);
extern u32 libc_strlen(const char *);
extern void *libc_memset(void *, int, int);
extern s32 libc_sprintf(char *, const char *, ...);
extern void text_window_init(void *, int, int, int, int, int, int, int, int);
extern void func_00456690(void *, u64, char *, u32, u64, f32, f32);
extern void func_004493D8(void);
extern void func_0044A540(int, int, int, int, s64);
/* Draws a screen with a picture and a short line of text followed by dots that grow every fourth
   frame. */
void func_004F6780(void) {
    u8 text_window[32];
    func_004E7E58(D_00328990.image, D_001DFD74[0], 512, 512);
    func_004492A8(1);
    __builtin_memcpy(D_00328990.text, D_00220A40, 8);
    if (!(frame_counter & 3)) {
        char *dots = D_00328990.dots;
        if (libc_strlen(dots) < 6) {
            dots[libc_strlen(dots)] = '.';
            dots[libc_strlen(dots) + 1] = 0;
        } else
            libc_memset(dots, 0, 7);
    }
    libc_sprintf(D_00328990.text, D_00220A48, D_00328990.text, D_00328990.dots);
    text_window_init(text_window, 0, screen_info[1], 0, screen_info[0], 333, 227, 16, 2);
    func_00456690(text_window, ee_rgb(128, 128, 128) | ee_alpha(128), D_00328990.text,
                  libc_strlen(D_00328990.text), ee_alpha(128), 1.0f, 1.0f);
    func_004493D8();
    func_0044A540(270, 300, 350, 470, (s32)ee_alpha(128));
}
