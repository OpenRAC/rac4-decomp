/* cflags: @divpad */
/* PAL version of func_L00_00764958: offsets divided by the 448-line frame height instead of 416. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;
extern f32 func_L00_0069C298(Widget *);
extern void gui_element_set_y_level(Widget *, f32);
extern void func_00506000(Widget *, s32);

/* Place a list's scroll thumb and its two parts between the track's ends. */
void func_L00_00769968(s32 first, s32 visible, s32 total, Widget *thumb, Widget *partA, Widget *partB, Widget *trackTop, Widget *trackBottom)
{
    s32 last = first + visible - 1;
    f32 y = func_L00_0069C298(thumb);
    f32 yA = func_L00_0069C298(partA);
    f32 yB = func_L00_0069C298(partB);
    f32 offsetA = y - yA;
    f32 offsetB = y - yB;
    f32 trackStart = func_L00_0069C298(trackTop) + 5.0f / 448.0f;
    f32 trackEnd = func_L00_0069C298(trackBottom) - 5.0f / 448.0f;
    f32 top = trackStart + 9.0f / 448.0f;
    f32 bottom = trackEnd - 9.0f / 448.0f;

    if (visible >= total) {
        func_00506000(thumb, 0);
        func_00506000(partA, 0);
        func_00506000(partB, 0);
    } else {
        func_00506000(thumb, 1);
        func_00506000(partA, 1);
        func_00506000(partB, 1);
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
