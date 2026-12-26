/* cflags: @ee296 @eeas -Os -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern const char str_amp[];
extern const char str_apos[];
extern const char str_quot[];
extern const char xml_less_than_entity[];
extern const char xml_greater_than_entity[];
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
            case '&':  out = xml_append(out, str_amp, 5); break;
            case '\'': out = xml_append(out, str_apos, 6); break;
            case '"':  out = xml_append(out, str_quot, 6); break;
            case '<':  out = xml_append(out, xml_less_than_entity, 4); break;
            case '>':  out = xml_append(out, xml_greater_than_entity, 4); break;
            }
        }
    }
    if (i != start)
        out = xml_append(out, text + start, i - start);
    return out;
}
