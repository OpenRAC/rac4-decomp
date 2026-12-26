#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern const char text_truncate_ellipsis[];
extern const char text_truncate_ellipsis_reserve[];
extern const char text_truncate_tagged_ellipsis[];
extern const char text_truncate_tagged_ellipsis_reserve[];
extern s32 libc_strlen(const char *text);
extern void *libc_strncpy(void *dst, const void *src, u32 n);
extern char *libc_strcat(char *dst, const char *src);
extern s32 text_fit_length_pal(const char *text, s32 width, const char *suffix, f32 scale);

/* Copies the text into out, cut to the length that fits the width times fraction, appending an
   ellipsis-like suffix when cut; with preserve set, a trailing ~2 code is kept in the suffix. */
void text_copy_truncated(char *out, const char *text, s32 preserve, f32 scale, f32 width, f32 fraction)
{
    s32 length = libc_strlen(text);
    const char *suffix = text_truncate_ellipsis;
    const char *widthSuffix = text_truncate_ellipsis_reserve;
    s32 fit_length;

    *out = '\0';
    if (preserve && length >= 2 && ((const u8 *)text)[length - 2] == '~' && ((const u8 *)text)[length - 1] == '2') {
        suffix = text_truncate_tagged_ellipsis;
        widthSuffix = text_truncate_tagged_ellipsis_reserve;
    }
    fit_length = text_fit_length_pal(text, (s32)((f32)(s32)(width * 512.0f) * fraction), widthSuffix, scale);
    libc_strncpy(out, text, fit_length);
    out[fit_length] = '\0';
    if (fit_length < length)
        libc_strcat(out, suffix);
}
