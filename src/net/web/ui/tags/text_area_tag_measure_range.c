/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_text_area_tag_cpp[];
extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 libc_strlen(u8 *);
extern void assert_fail(char *arg0, s32 arg1);

/* Returns the drawn width of the bytes between two positions of a string, or 0 for an empty
   range. */
f32 text_area_tag_measure_range(u8 *tag, s32 a1, u8 *text, s32 start, s32 end)
{
    u8 buf[0x3000];
    void **h;
    s32 length;

    length = end - start;
    if (length > 0) {
        if (length >= *(s32 *)(tag + 0xB8)) assert_fail(str_text_area_tag_cpp, 0x65D);
        h = **(void ****)(tag + 0x80);
        libc_memset(buf, 0, 0x3000);
        libc_memcpy(buf, text + start, length);
        buf[length] = 0;
        *(s32 *)(tag + 0x180) = *(s32 *)(tag + 0x180) + 1;
        return (*(f32 (**)(void *, s32, u8 *, s32))((u8 *)*h + 0x14))(h, *(s32 *)(tag + 0x144), buf, libc_strlen(buf));
    }
    return 0.0f;
}
