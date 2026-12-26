/* cflags: -O2 -G8 */
#include "common.h"

#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 (*active)(void);
    s32 (*prepare)(s32, s32);
    s32 (*start)(void);
    s32 (*length)(void);
} Hooks;

extern s32 D_00221544, packet_buffer_write_limit, D_0021EE6C;
extern u32 *D_00221548, *display_list_cursor;
extern void shadow_volumes_draw(s32, s32, s32, s32, s32);
extern void shadow_shapes_build(s32, s32);

/* Build the optional packet chain and link it to the saved packet position. */
void shadow_volumes_queue(void)
{
    Hooks *hooks = class_vtable_get(0x2604, 0, 20);
    s32 active;
    s32 first, length;
    s32 initial;
    u32 *head;

    active = hooks ? hooks->active() : 0;
    if (!D_00221544 && !active) {
        D_00221548[0] = 0x10000000;
        D_00221548[1] = 0;
        D_00221548[2] = 0;
        D_00221548[3] = 0;
        return;
    }
    head = display_list_cursor;
    initial = 1;
    display_list_cursor += 4;
    D_00221548[0] = 0x20000000;
    D_00221548[1] = (u32)display_list_cursor;
    D_00221548[2] = 0;
    D_00221548[3] = 0;
    if (active && hooks->prepare(packet_buffer_write_limit, D_0021EE6C)) {
        first = hooks->start();
        length = hooks->length();
        shadow_volumes_draw(packet_buffer_write_limit, first, length, 1, 1);
        initial = 0;
    }
    if (D_00221544) {
        shadow_shapes_build(packet_buffer_write_limit, D_0021EE6C);
        shadow_volumes_draw(packet_buffer_write_limit, 0, 32, initial, 0);
    }
    display_list_cursor[0] = 0x20000000;
    display_list_cursor[1] = (u32)(D_00221548 + 4);
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0;
    display_list_cursor += 4;
    head[0] = 0x20000000;
    head[1] = (u32)display_list_cursor;
    head[2] = 0;
    head[3] = 0;
}
