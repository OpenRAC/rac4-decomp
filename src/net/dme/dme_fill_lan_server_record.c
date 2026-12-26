/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 v[2]; } Id;
typedef struct { s32 v[4]; } LongId;
typedef struct { s32 v[18]; } Name;
typedef struct { s32 v[8]; } Key;

typedef struct {
    void *f0;
    s32 f4;
    s32 port;
    s32 second_port;
    u32 address;
    void *f14;
    Name name;
    s32 id_kind;
    Id id;
    s32 f6C;
    s32 has_key;
    s32 f74;
    void *f78;
    Key key;
    s32 f9C;
} Session;

typedef struct {
    u16 port;
    u16 second_port;
    s32 f4;
    u32 address;
    s8 addressText[16];
    void *f1C;
    s32 f20;
    s32 id_kind;
    LongId id;
    s32 f38;
    s32 f3C;
    void *f40;
    Name name;
    Key key;
} Record;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s8 dme_version_format[];

/* Fills the record at dst from the session at src: the address as a number and as text, the two ports, the name, the
 * identifier with its kind, and the key when the session has one. */
s32 dme_fill_lan_server_record(Record *dst, Session *src) {
    void *first;
    s32 second;
    void *context;
    s32 kind;
    s32 extra;

    dst->address = src->address;
    libc_sprintf(dst->addressText, dme_version_format, src->address >> 24, ((u8 *)&src->address)[2], src->address & 0xFFFF);
    first = src->f0;
    second = src->f4;
    context = src->f14;
    dst->f20 = second;
    dst->port = src->port;
    dst->second_port = src->second_port;
    dst->f1C = first;
    dst->f40 = context;
    dst->name = src->name;
    kind = src->id_kind;
    extra = src->f6C;
    dst->id_kind = kind;
    dst->f38 = extra;
    dst->id = *(LongId *)&src->id;
    dst->id_kind = src->id_kind;
    if (src->id_kind == 2) {
        dst->id_kind = 5;
    }
    *(Id *)&dst->id = src->id;
    dst->f38 = src->f6C;
    if (src->has_key != 0) {
        s32 count = src->f74;
        void *data = src->f78;

        dst->f3C = count;
        dst->f40 = data;
        dst->key = src->key;
        dst->f4 = src->f9C;
    }
    return 0;
}
