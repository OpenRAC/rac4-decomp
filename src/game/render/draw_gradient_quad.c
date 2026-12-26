#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int Quad __attribute__((mode(TI)));
extern u8 *display_list_cursor;
extern Quad gradient_quad_gif_tag;
/* Queues an untextured quad from four packed vertices, with the first color on vertices 0 and 2
   and the second on 1 and 3. */
void draw_gradient_quad(const u64 *vertices, const s32 *colors)
{
    u8 *first, *next, *cursor;
    *(u32 *)(display_list_cursor + 0) = 0x10000005;
    *(u32 *)(display_list_cursor + 4) = 0;
    *(u32 *)(display_list_cursor + 8) = 0;
    *(u32 *)(display_list_cursor + 12) = 0x50000005;
    cursor = (u8 *)display_list_cursor;
    display_list_cursor = cursor + 16;
    *(Quad *)(cursor + 16) = gradient_quad_gif_tag;
    first = (u8 *)display_list_cursor;
    next = first + 16;
    display_list_cursor = next;
    *(u64 *)(first + 16) = 0x4C;
    *(u64 *)(next + 8) = (s64)colors[0];
    *(u64 *)(next + 16) = vertices[0];
    *(u64 *)(next + 24) = vertices[2];
    *(u64 *)(next + 32) = (s64)colors[1];
    *(u64 *)(next + 40) = vertices[1];
    *(u64 *)(next + 48) = vertices[3];
    *(u64 *)(next + 56) = 0;
    display_list_cursor += 64;
}
