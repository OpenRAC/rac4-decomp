#include "common.h"

typedef struct {
    u8 pad000[0x260];
    f32 x;
    f32 y;
} Widget;

/* Sets the two coordinates of a widget. */
void func_L00_0071AEE0(Widget *widget, f32 x, f32 y) {
    widget->x = x;
    widget->y = y;
}
