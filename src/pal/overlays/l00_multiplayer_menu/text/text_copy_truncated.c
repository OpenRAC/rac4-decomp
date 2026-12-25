#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern const char D_L00_00221838[];
extern const char D_L00_00221840[];
extern const char D_L00_00221848[];
extern const char D_L00_00221850[];
extern s32 libc_strlen(const char *text);
extern void *libc_strncpy(void *dst, const void *src, u32 n);
extern char *func_0011A5D0(char *dst, const char *src);
extern s32 func_L00_00769700(const char *text, s32 width, const char *suffix, f32 scale);

/* Copies the text into out, cut to the length that fits the width times fraction, appending an
   ellipsis-like suffix when cut; with preserve set, a trailing ~2 code is kept in the suffix. */
void text_copy_truncated(char *out, const char *text, s32 preserve, f32 scale, f32 width, f32 fraction)
{
    s32 length = libc_strlen(text);
    const char *suffix = D_L00_00221838;
    const char *widthSuffix = D_L00_00221840;
    s32 fit_length;

    *out = '\0';
    if (preserve && length >= 2 && ((const u8 *)text)[length - 2] == '~' && ((const u8 *)text)[length - 1] == '2') {
        suffix = D_L00_00221848;
        widthSuffix = D_L00_00221850;
    }
    fit_length = func_L00_00769700(text, (s32)((f32)(s32)(width * 512.0f) * fraction), widthSuffix, scale);
    libc_strncpy(out, text, fit_length);
    out[fit_length] = '\0';
    if (fit_length < length)
        func_0011A5D0(out, suffix);
}
