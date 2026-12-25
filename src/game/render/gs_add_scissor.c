#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern void * display_list_cursor;

typedef struct { char pad[0x150]; s16 x, y; } Type1;
extern Type1 display_settings;
/* Write the bounded rectangle into the command buffer. */
void gs_add_scissor(s32 left, s32 right, s32 top, s32 bottom) {
 s32 max_x = display_settings.x - 1;
 s32 max_y = display_settings.y - 1;
 if (right > max_x) right = max_x;
 if (bottom > max_y) bottom = max_y;
 if (left < 0) left = 0;
 if (top < 0) top = 0;
 *(s32 *)((u8 *)display_list_cursor + 0) = 0x10000002;
 *(s32 *)((u8 *)display_list_cursor + 4) = 0;
 *(s32 *)((u8 *)display_list_cursor + 8) = 0;
 *(s32 *)((u8 *)display_list_cursor + 12) = 0x50000002;
 *(s32 *)((u8 *)display_list_cursor + 16) = 0x8001;
 *(s32 *)((u8 *)display_list_cursor + 20) = 0x10000000;
 *(s32 *)((u8 *)display_list_cursor + 24) = 14;
 *(s32 *)((u8 *)display_list_cursor + 28) = 0;
 *(s64 *)((u8 *)display_list_cursor + 32) = left | ((u64)(s64)right << 16) | ((u64)(s64)top << 32) | ((u64)(s64)bottom << 48);
 *(s32 *)((u8 *)display_list_cursor + 40) = 0x40;
 *(s32 *)((u8 *)display_list_cursor + 44) = 0;
 display_list_cursor = (u8 *)display_list_cursor + 48;
}
