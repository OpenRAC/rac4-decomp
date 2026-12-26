/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { char _p0[0x698]; char f698[0x8004]; s32 f869C; } Obj;
typedef struct { s32 n; void *p; } Scan;
extern void *http_parse_status_line(Obj *, void *);
extern s32 http_parse_header_line(Obj *, void **, s32 *);
extern void assert_fail(char *, s32);
extern char str_chttp_cpp[];

/* Parses the buffer of the object item by item and returns the count; reports and sets the state on failure. */
s32 http_connection_parse_headers(Obj *o) {
    Scan s;
    s.n = 0;
    s.p = o->f698;
    s.p = http_parse_status_line(o, s.p);
    if (s.p == 0) {
        assert_fail(str_chttp_cpp, 0x2B3);
        o->f869C = 0x258;
    } else {
        while (http_parse_header_line(o, &s.p, &s.n) != 0) {
        }
    }
    return s.n;
}
