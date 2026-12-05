#include "common.h"

extern s32 func_0011AB04(const char *);
extern s32 func_0011D9A8(void *, const char *, ...);
extern char *func_0011AFC8(char *, const char *, u32);
extern const char D_L00_002216B0[];
extern s32 *D_0021DDF8;

/* Read the leading identifier and copy the text after its first space. */
s32 func_L00_0075A9F8(void *unused, char *line, char *text, u32 capacity)
{
    s32 identifier;
    s32 result = 0;

    if (line && func_0011AB04(line)) {
        if (func_0011D9A8(line, D_L00_002216B0, &identifier) == 1) {
            const unsigned char *suffix = (const unsigned char *)line;

            if (*suffix++ != ' ') {
                do {
                } while (*suffix++ != ' ');
            }
            func_0011AFC8(text, (const char *)suffix, capacity);
            text[capacity - 1] = '\0';
            result = identifier != D_0021DDF8[2];
        }
    }

    return result;
}
