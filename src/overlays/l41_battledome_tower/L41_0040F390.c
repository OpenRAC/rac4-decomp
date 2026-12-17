#include "common.h"
typedef struct {
    u8 pad[0x26];
    u8 a[10], b[10], c[10];
} Slots;
typedef struct {
    u8 pad[0xAC];
    Slots *slots;
} Object;
extern u8 *D_L41_0021DFF0;
f32 func_L41_0040F390(Object *obj, s32 i) {
    Slots *s = obj->slots;
    f32 result = 1.0f;
    s32 index;
    s32 v;
    u8 *p;
    if ((u32)i < 10) {
        index = -1;
        if (s->a[i]) {
            v = s->a[i];
            if (v)
                index = v;
        }
        if (s->b[i]) {
            v = s->b[i];
            if (v)
                index = v + 2;
        }
        if (s->c[i]) {
            v = s->c[i];
            if (v)
                index = v + 6;
        }
        p = D_L41_0021DFF0;
        if (index != -1 && p[0x4B])
            result = (f32)(p + index)[0x4B] / (f32)p[0x4B];
    }
    return result;
}
