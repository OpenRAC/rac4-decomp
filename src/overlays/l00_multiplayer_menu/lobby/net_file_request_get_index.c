#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 tag;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the request's record index, the low 12 bits of its tag word. */
s32 net_file_request_get_index(Type1 *request) {
    return request->tag & 0xFFF;
}
