/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/core.h"
#include "names/pal/game.h"

/* A box of text: its place and the height of a line. */
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 y;
    s16 fC;
    s16 fE;
    s16 height;
    s16 f12;
    s16 f14[4];
} Box;

extern u32 libc_strlen(const char *);
extern void font_draw_wrapped_text(Box *, f32, f32, long, const char *, u32, unsigned long);

void text_draw_three_lines(Box *place, s32 color, char *first, s32 a3, s32 a4, s32 a5, s32 a6, char *second, char *third, s32 a9) STACK_ARGS;

/* Draws up to three texts below each other in a box: the second starts eleven lines down, the third one line below that. */
void text_draw_three_lines(Box *place, s32 color, char *first, s32 a3, s32 a4, s32 a5, s32 a6, char *second, char *third, s32 a9)
{
    Box box = *place;

    font_draw_wrapped_text(&box, 1.0f, 1.0f, color, first, first != 0 ? libc_strlen(first) : 0, 0x80000000);
    box.y += box.height * 11;
    font_draw_wrapped_text(&box, 1.0f, 1.0f, color, second, second != 0 ? libc_strlen(second) : 0, 0x80000000);
    box.y += box.height;
    font_draw_wrapped_text(&box, 1.0f, 1.0f, color, third, third != 0 ? libc_strlen(third) : 0, 0x80000000);
}
