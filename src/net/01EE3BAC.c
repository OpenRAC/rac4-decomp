/* cflags: @ee296 @eeas -Os -G0 */
#include "common.h"

extern const char D_0019AEB8[];
extern const char D_0019AEC0[];
extern const char D_0019AEC8[];
extern const char D_0019AED0[];
extern const char D_0019AED8[];
extern char *func_01EE3B50(char *, const char *, u32);

/* Copy plain runs as a block and escape the five XML delimiters. */
char *func_01EE3BAC(char *out, const char *text, u32 length)
{
    u32 i, start = 0;
    for (i = 0; i < length; i++) {
        char c = text[i];
        if (c == '&' || c == '<' || c == '>' || c == '\'' || c == '"') {
            if (i != start)
                out = func_01EE3B50(out, text + start, i - start);
            start = i + 1;
            switch (c) {
            case '&':  out = func_01EE3B50(out, D_0019AEB8, 5); break;
            case '\'': out = func_01EE3B50(out, D_0019AEC0, 6); break;
            case '"':  out = func_01EE3B50(out, D_0019AEC8, 6); break;
            case '<':  out = func_01EE3B50(out, D_0019AED0, 4); break;
            case '>':  out = func_01EE3B50(out, D_0019AED8, 4); break;
            }
        }
    }
    if (i != start)
        out = func_01EE3B50(out, text + start, i - start);
    return out;
}
