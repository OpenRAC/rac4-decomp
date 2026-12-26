#include "common.h"
#include "names/game.h"

typedef struct {
    char p0[0x34];
    s32 f34;
    s32 f38;
    char p3C[4];
    u16 flags;
    char p42[2];
    u16 initial_index;
    char p46[8];
    u16 current_index;
    char p50;
    u8 f51;
    u8 f52;
} UiTextInfo;
typedef struct {
    char p0[0x40];
    UiTextInfo *info;
} UiTextWidget;

/* Clears playback state, preserving the flagged initial index. */
void ui_text_widget_reset_scroll(UiTextWidget *a)
{
    u16 x = 0;
    a->info->f51 = 0;
    if (a->info->flags & 8)
        x = a->info->initial_index;
    a->info->current_index = x;
    a->info->f52 = 0;
    a->info->f38 = 0;
    a->info->f34 = 0;
}
