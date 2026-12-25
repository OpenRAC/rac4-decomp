/* cflags: -O2 -G8 */
#include "common.h"

#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 (*active)(void);
    s32 (*prepare)(s32, s32);
    s32 (*start)(void);
    s32 (*length)(void);
} Hooks;

extern s32 D_00221444, D_00221314, D_0021EDEC;
extern u32 *D_00221448, *display_list_cursor;
extern void func_004DD150(s32, s32, s32, s32, s32);
extern void func_004DD548(s32, s32);

/* Build the optional packet chain and link it to the saved packet position. */
void func_0046CCB8(void)
{
    Hooks *hooks = class_vtable_get(0x2604, 0, 20);
    s32 active;
    s32 first, length;
    s32 initial;
    u32 *head;

    active = hooks ? hooks->active() : 0;
    if (!D_00221444 && !active) {
        D_00221448[0] = 0x10000000;
        D_00221448[1] = 0;
        D_00221448[2] = 0;
        D_00221448[3] = 0;
        return;
    }
    head = display_list_cursor;
    initial = 1;
    display_list_cursor += 4;
    D_00221448[0] = 0x20000000;
    D_00221448[1] = (u32)display_list_cursor;
    D_00221448[2] = 0;
    D_00221448[3] = 0;
    if (active && hooks->prepare(D_00221314, D_0021EDEC)) {
        first = hooks->start();
        length = hooks->length();
        func_004DD150(D_00221314, first, length, 1, 1);
        initial = 0;
    }
    if (D_00221444) {
        func_004DD548(D_00221314, D_0021EDEC);
        func_004DD150(D_00221314, 0, 32, initial, 0);
    }
    display_list_cursor[0] = 0x20000000;
    display_list_cursor[1] = (u32)(D_00221448 + 4);
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0;
    display_list_cursor += 4;
    head[0] = 0x20000000;
    head[1] = (u32)display_list_cursor;
    head[2] = 0;
    head[3] = 0;
}
