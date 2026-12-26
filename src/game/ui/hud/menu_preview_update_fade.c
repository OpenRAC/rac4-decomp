#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s16 mode;
    s16 frames;
    f32 progress_per_frame;
    char pad[0x38];
    u8 alpha;
} State;
extern State menu_preview;
/* Sets the preview's alpha from its progress (value times factor): fading out in modes 0, 6 and
   7 and fading in `in` mode 1. */
void menu_preview_update_fade(void)
{
    f32 progress = menu_preview.frames * menu_preview.progress_per_frame;
    if (menu_preview.mode == 0 || menu_preview.mode == 6 || menu_preview.mode == 7)
        menu_preview.alpha = (s32)((1.0f - progress) * 128.0f);
    else if (menu_preview.mode == 1)
        menu_preview.alpha = (s32)(progress * 128.0f);
}
