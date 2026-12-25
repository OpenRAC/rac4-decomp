#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x1C];
    void (*f1C)(Type1 *, f32);
};
struct Type1 {
    char _p0[0x8];
    Type2 *f8;
    s32 fC;
    char _p10[0x1C];
    f32 f2C;
};

s32 func_00501940();
s32 func_00501960();

/* Draws the element through its draw method when it is visible and its combined alpha is above
   0.001, then restores two render settings if flag 0x4000 is set. */
void gui_element_draw(Type1 *element, f32 alpha) {
    f32 temp_f1;
    f32 var_f12;

    var_f12 = alpha;
    if ((element->fC & 1) && (var_f12 > 0.001f)) {
        temp_f1 = element->f2C;
        if (temp_f1 > 0.001f) {
            if (temp_f1 < 0.999f) {
                var_f12 *= temp_f1;
            }
            element->f8->f1C(element, var_f12);
        }
    }
    if (element->fC & 0x4000) {
        func_00501960();
        func_00501940();
    }
}
