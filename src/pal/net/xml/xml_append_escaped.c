/* cflags: @ee296 @eeas -Os -G0 */
#include "common.h"
#include "names/pal/net.h"

extern const char D_0019AF38[];
extern const char D_0019AF40[];
extern const char D_0019AF48[];
extern const char D_0019AF50[];
extern const char D_0019AF58[];
extern char *xml_append(char *, const char *, u32);

/* Copies text to out, replacing the five XML delimiters with their entities, and returns the end
   position. */
char *xml_append_escaped(char *out, const char *text, u32 length)
{
    u32 i, start = 0;
    for (i = 0; i < length; i++) {
        char c = text[i];
        if (c == '&' || c == '<' || c == '>' || c == '\'' || c == '"') {
            if (i != start)
                out = xml_append(out, text + start, i - start);
            start = i + 1;
            switch (c) {
            case '&':  out = xml_append(out, D_0019AF38, 5); break;
            case '\'': out = xml_append(out, D_0019AF40, 6); break;
            case '"':  out = xml_append(out, D_0019AF48, 6); break;
            case '<':  out = xml_append(out, D_0019AF50, 4); break;
            case '>':  out = xml_append(out, D_0019AF58, 4); break;
            }
        }
    }
    if (i != start)
        out = xml_append(out, text + start, i - start);
    return out;
}
