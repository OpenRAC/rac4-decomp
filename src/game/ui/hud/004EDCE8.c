#include "common.h"
typedef struct {
    s16 mode;
    s16 frames;
    f32 progress_per_frame;
    char pad[0x38];
    u8 alpha;
} State;
extern State D_00327A60;
/* Sets the preview's alpha from its progress (value times factor): fading out in modes 0, 6 and
   7 and fading in `in` mode 1. */
void func_004EDCE8(void)
{
    f32 progress = D_00327A60.frames * D_00327A60.progress_per_frame;
    if (D_00327A60.mode == 0 || D_00327A60.mode == 6 || D_00327A60.mode == 7)
        D_00327A60.alpha = (s32)((1.0f - progress) * 128.0f);
    else if (D_00327A60.mode == 1)
        D_00327A60.alpha = (s32)(progress * 128.0f);
}
