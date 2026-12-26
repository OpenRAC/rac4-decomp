#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpFont MpFont;
struct MpFont {
    s32 vtable;
    f32 scale;
};

extern s32 mp_font_vtable_view[];
#define D_004C1E90 (D_004C1E90_[0])

/* Initializes a text object with its method table and a scale of 1. */
void *mp_font_init(MpFont *font) {
    font->vtable = &mp_font_vtable;
    font->scale = 1.0f;
    return font;
}
