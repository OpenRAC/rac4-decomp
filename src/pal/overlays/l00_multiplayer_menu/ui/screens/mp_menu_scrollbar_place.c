/* cflags: @divpad */
/* PAL version of func_L00_00764958: offsets divided by the 448-line frame height instead of 416. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;
extern f32 gui_element_get_y_level(Widget *);
extern void gui_element_set_y_level(Widget *, f32);
extern void gui_element_set_visible(Widget *, s32);

/* Place a list's scroll thumb and its two parts between the track's ends. */
void mp_menu_scrollbar_place(s32 first, s32 visible, s32 total, Widget *thumb, Widget *partA, Widget *partB, Widget *trackTop, Widget *trackBottom)
{
    s32 last = first + visible - 1;
    f32 y = gui_element_get_y_level(thumb);
    f32 yA = gui_element_get_y_level(partA);
    f32 yB = gui_element_get_y_level(partB);
    f32 offsetA = y - yA;
    f32 offsetB = y - yB;
    f32 trackStart = gui_element_get_y_level(trackTop) + 5.0f / 448.0f;
    f32 trackEnd = gui_element_get_y_level(trackBottom) - 5.0f / 448.0f;
    f32 top = trackStart + 9.0f / 448.0f;
    f32 bottom = trackEnd - 9.0f / 448.0f;

    if (visible >= total) {
        gui_element_set_visible(thumb, 0);
        gui_element_set_visible(partA, 0);
        gui_element_set_visible(partB, 0);
    } else {
        gui_element_set_visible(thumb, 1);
        gui_element_set_visible(partA, 1);
        gui_element_set_visible(partB, 1);
        if (first <= 0) {
            y = top;
        } else if (last >= total - 1) {
            y = bottom;
        } else {
            f32 ratio;

            ratio = (f32)first / (f32)(total - visible);
            y = top + ratio * (bottom - top);
        }
        gui_element_set_y_level(thumb, y);
        gui_element_set_y_level(partA, y - offsetA);
        gui_element_set_y_level(partB, y - offsetB);
    }
}
