#include "common.h"
#include "names/levels.h"

#ifndef L01_00513F68_CALLBACKDATA_DEFINED
#define L01_00513F68_CALLBACKDATA_DEFINED
typedef struct {
    f32 value;
    u8 *entries;
    u32 unknown08;
    s32 count;
    f32 *values10;
    f32 *values14;
    s32 arg18;
    s32 arg1C;
} L01_00513F68_CallbackData;
#endif

void draw_moby_point_strips(
    void *object,
    void *entry,
    s32 flag,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 value1,
    f32 value2,
    f32 value3
);

/* Scrolls the value down by 0.1 (wrapping at -8) and draws each entry of the list with it. */
void moby_scroll_glow_draw(void *moby)
{
    L01_00513F68_CallbackData *data;
    f32 scroll;
    s32 i;

    data = *(L01_00513F68_CallbackData **)((u8 *)moby + 0xAC);

    scroll = data->value - 0.1f;
    data->value = scroll;

    if (scroll <= -8.0f) {
        data->value = scroll + 8.0f;
    }

    for (i = 0; i < data->count; i++) {
        draw_moby_point_strips(
            moby,
            data->entries + (i * 16),
            1,
            data->arg18,
            data->arg1C,
            0x17,
            data->values14[i],
            data->values10[i],
            data->value
        );
    }
}
