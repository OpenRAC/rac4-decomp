#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    u32 tag;
};

s32 libc_sprintf(s32, void *, s32, u32);
extern s32 net_file_tag_format_view[];
#define D_002217F8 (D_002217F8_[0])

/* Writes the request's tag string (record index and serial number) into the given buffer. */
void net_file_request_format_tag(Type1 *request, s32 output) {
    u32 temp_a2;

    temp_a2 = request->tag;
    libc_sprintf(output, &net_file_tag_format, temp_a2 & 0xFFF, temp_a2 >> 0xC);
}
