/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"
int tactical_cell_add_value_0();
int tactical_cell_add_mark_a();
int tactical_cell_add_mark_b();
f32 tactical_cell_add_value_3();
f32 tactical_cell_add_value_4();
int tactical_cell_add_value_5();
int tactical_cell_add_value_6();
/* Returns the cell handler for a brush's kind (0 to 6), or 0 for none. */
unsigned int tactical_brush_get_handler(unsigned char *brush)
{
    if (brush) {
        int kind = brush[17];
        if (kind == 0) return (unsigned int)tactical_cell_add_value_0;
        if (kind == 1) return (unsigned int)tactical_cell_add_mark_a;
        if (kind == 2) return (unsigned int)tactical_cell_add_mark_b;
        if (kind == 3) return (unsigned int)tactical_cell_add_value_3;
        if (kind == 4) return (unsigned int)tactical_cell_add_value_4;
        if (kind == 5) return (unsigned int)tactical_cell_add_value_5;
        if (kind == 6) goto success;
    }
    return 0;
success:
    return (unsigned int)tactical_cell_add_value_6;
}
