#include "common.h"
#include "ee_color.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct {
    int image;
    char text[64];
    /* The sixth dot can be followed by a write at index 7. */
    char dots[8];
} Screen;
extern Screen loading_text_screen;
extern int vram_frame_buffer_address[], frame_counter;
extern s32 screen_info[];
extern char str_loading[], loading_text_join_format[];
extern int texture_add_upload(int, int, int, int);
extern void texture_uploads_frame_begin(int);
extern u32 libc_strlen(const char *);
extern void *libc_memset(void *, int, int);
extern s32 libc_sprintf(char *, const char *, ...);
extern void text_window_init(void *, int, int, int, int, int, int, int, int);
extern void font_draw_wrapped_text(void *, u64, char *, u32, u64, f32, f32);
extern void dma_close_draw_section(void);
extern void draw_screen_rect(int, int, int, int, s64);
/* Draws a screen with a picture and a short line of text followed by dots that grow every fourth
   frame. */
void loading_text_screen_draw(void) {
    u8 text_window[32];
    texture_add_upload(loading_text_screen.image, vram_frame_buffer_address[0], 512, 512);
    texture_uploads_frame_begin(1);
    __builtin_memcpy(loading_text_screen.text, str_loading, 8);
    if (!(frame_counter & 3)) {
        char *dots = loading_text_screen.dots;
        if (libc_strlen(dots) < 6) {
            dots[libc_strlen(dots)] = '.';
            dots[libc_strlen(dots) + 1] = 0;
        } else
            libc_memset(dots, 0, 7);
    }
    libc_sprintf(loading_text_screen.text, loading_text_join_format, loading_text_screen.text, loading_text_screen.dots);
    text_window_init(text_window, 0, screen_info[1], 0, screen_info[0], 333, 227, 16, 2);
    font_draw_wrapped_text(text_window, ee_rgb(128, 128, 128) | ee_alpha(128), loading_text_screen.text,
                  libc_strlen(loading_text_screen.text), ee_alpha(128), 1.0f, 1.0f);
    dma_close_draw_section();
    draw_screen_rect(270, 300, 350, 470, (s32)ee_alpha(128));
}
