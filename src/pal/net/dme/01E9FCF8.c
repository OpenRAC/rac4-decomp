/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef enum { VALID_NO, VALID_YES } Valid;
typedef enum { TAG_NONE, TAG_SET } Tag;

typedef struct { s32 v[18]; } Details;
typedef struct { s32 v[8]; } Label;
typedef struct { u8 bytes[8]; } Address;
typedef union {
    struct { s32 v[4]; } raw;
    struct {
        Address address;
        s32 port;
        s32 present;
    } fields;
} Location;

typedef struct {
    Valid valid;
    s32 identity;
    s32 connected;
    s32 count;
    u32 version;
    Tag tag;
    Details details;
    s32 kind;
    Location location;
    s32 localAddress;
    Tag localTag;
    Label label;
    s32 mode;
} Description;

typedef struct {
    u16 connected;
    u16 count;
    s32 mode;
    u32 version;
    char text[16];
    Valid valid;
    s32 identity;
    s32 kind;
    Location location;
    s32 port;
    s32 localAddress;
    Tag tag;
    Details details;
    Label label;
} Announcement;

extern char dme_version_format[];
extern s32 libc_sprintf(char *, const char *, ...);

/* Expand a peer descriptor and format the packed version for display.
 * valid and tag have types of their own: with s32 the compiler orders their loads differently. */
s32 func_01E9FCF8__pal(Announcement *out, Description *in)
{
    out->version = in->version;
    libc_sprintf(out->text, dme_version_format, in->version >> 24,
                  (in->version >> 16) & 255, in->version & 0xFFFF);
    out->valid = in->valid;
    out->identity = in->identity;
    out->connected = in->connected;
    out->count = in->count;
    out->tag = in->tag;
    out->details = in->details;
    {
        s32 kind = in->kind;
        s32 port = in->location.fields.port;
        out->kind = kind;
        out->port = port;
    }
    out->location.raw = in->location.raw;
    out->kind = in->kind;
    if (in->kind == 2)
        out->kind = 5;
    out->location.fields.address = in->location.fields.address;
    out->port = in->location.fields.port;
    if (in->location.fields.present) {
        out->localAddress = in->localAddress;
        out->tag = in->localTag;
        out->label = in->label;
        out->mode = in->mode;
    }
    return 0;
}
