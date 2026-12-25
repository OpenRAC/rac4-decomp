/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

extern f32 D_002203DC;
extern f32 D_002203E0;
extern f32 D_002203FC;
extern f32 D_00220400;
extern f32 D_00220418;
extern char D_00221978[];
extern char D_00221980[];

extern s32 func_L00_0077D1C0(s32);
extern void func_00454A70(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);

typedef struct {
    f32 x0;
    f32 x4;
} Font;

void func_L00_0077D588(Font *font, f32 x, f32 y, s32 arg3, u32 color, s32 a3, s32 t0, s32 flag, s32 t2, s32 t3, s32 len, s32 b, s32 c, s32 arg9) STACK_ARGS;

/* Draws a text at a position scaled by the font's size, with one of two format strings; does nothing
 * while func_L00_0077D1C0 rules it out. */
void func_L00_0077D588(Font *font, f32 x, f32 y, s32 arg3, u32 color, s32 a3, s32 t0, s32 flag, s32 t2, s32 t3, s32 len, s32 b, s32 c, s32 arg9)
{
    char *str;
    f32 s;

    if (func_L00_0077D1C0(arg9) != 0) {
        return;
    }
    str = flag != 0 ? D_00221978 : D_00221980;
    s = font->x4;
    y *= s;
    x *= s;
    func_00454A70((f32)(s32)(x * D_002203FC), (f32)(s32)((y - D_00220418) * D_00220400),
                  D_002203DC, color, (s32)str, len, D_002203E0, 1, 0, 0, 0.0f, 0.0f);
}
