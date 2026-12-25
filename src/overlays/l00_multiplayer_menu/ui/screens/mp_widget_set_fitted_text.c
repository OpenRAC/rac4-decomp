/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
extern void libc_memset(void *, int, int);
extern float func_L00_0069C148(int);
extern void text_copy_truncated(void *, int, int, float, float, float);
/* Fits the text to the widget's width at the given scale and sets it on the widget, using method
   0x28 when the flag is set and method 0xE8 otherwise. */
void mp_widget_set_fitted_text(int text, int preserve, int color, void *widget, int primary, float fraction)
{
    char buffer[80];
    float width;
    float scale;
    void **table;
    libc_memset(buffer, 0, 80);
    width = func_L00_0069C148(color);
    table = *(void ***)((char *)widget + 88);
    scale = ((float (*)(void *))table[72])(widget);
    text_copy_truncated(buffer, text, preserve, scale, width, fraction);
    if (primary)
        ((void (*)(void *, void *))(*(void ***)((char *)widget + 88))[10])(widget, buffer);
    else
        ((void (*)(void *, void *))(*(void ***)((char *)widget + 88))[58])(widget, buffer);
}
