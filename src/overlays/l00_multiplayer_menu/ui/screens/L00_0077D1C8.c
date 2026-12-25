#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 vtable;
    f32 scale;
};

extern s32 D_004C1E90_[];
#define D_004C1E90 (D_004C1E90_[0])

/* Initializes a text object with its method table and a scale of 1. */
void *func_L00_0077D1C8(Type1 *font) {
    font->vtable = &D_004C1E90;
    font->scale = 1.0f;
    return font;
}
