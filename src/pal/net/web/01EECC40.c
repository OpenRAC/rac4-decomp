/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-G0 */
#include "common.h"
typedef struct Obj Obj;
typedef struct {
    u8 pad[0x44];
    void (*dispatch)(Obj *, s32, u32, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
} Table;
struct Obj { Table *table; };
/* Draws a rectangle with mode 1, no texture and depth 200000. */
void func_01EECC40__pal(Obj *self, u32 a, u32 b, f32 x, f32 y, f32 z, f32 w)
{
    self->table->dispatch(self, 0, a, b, 1, 0, 0, 0, x, y, z, w, 200000.0f);
}
