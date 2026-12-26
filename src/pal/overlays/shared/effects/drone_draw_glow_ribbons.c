/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

struct CallContext;
struct CallParameters;

extern s32 draw_camera;
extern struct CallParameters D_003AB1A0;

extern void ribbon_draw(void *context, void *records, s32 count,
                        void *parameters, f32 scale);

/* Draws the drone's six glow ribbons, faded by the charge count at pvars +0x8A8 over 12. */
void drone_draw_glow_ribbons(void *object)
{
    u8 *data = *(u8 **)((u8 *)object + 0xAC);
    f32 scale = (f32)*(s32 *)(data + 0x8A8) / 12.0f;

    ribbon_draw(&draw_camera, data + 0x5A0, 2, &D_003AB1A0, scale);
    ribbon_draw(&draw_camera, data + 0x620, 2, &D_003AB1A0, scale);
    ribbon_draw(&draw_camera, data + 0x6A0, 2, &D_003AB1A0, scale);
    ribbon_draw(&draw_camera, data + 0x720, 2, &D_003AB1A0, scale);
    ribbon_draw(&draw_camera, data + 0x7A0, 2, &D_003AB1A0, scale);
    ribbon_draw(&draw_camera, data + 0x820, 2, &D_003AB1A0, scale);
}
