/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { s32 v[2]; } Id;
typedef struct { s32 v[4]; } LongId;
typedef struct { s32 v[18]; } Name;
typedef struct { s32 v[8]; } Key;

typedef struct {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u32 address;
    void *f14;
    Name name;
    s32 f60;
    Id id;
    s32 f6C;
    s32 f70;
    s32 f74;
    void *f78;
    Key key;
    s32 f9C;
} Session;

typedef struct {
    u16 f0;
    u16 f2;
    s32 f4;
    u32 address;
    s8 addressText[16];
    void *f1C;
    s32 f20;
    s32 f24;
    LongId id;
    s32 f38;
    s32 f3C;
    void *f40;
    Name name;
    Key key;
} Record;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s8 D_00195CF8[];

/* Fills the record at dst from the session at src: the address as a number and as text, the two ports, the name, the
 * identifier with its kind, and the key when the session has one. */
s32 func_01E9FCF8(Record *dst, Session *src) {
    void *first;
    s32 second;
    void *context;
    s32 kind;
    s32 extra;

    dst->address = src->address;
    libc_sprintf(dst->addressText, D_00195CF8, src->address >> 24, ((u8 *)&src->address)[2], src->address & 0xFFFF);
    first = src->f0;
    second = src->f4;
    context = src->f14;
    dst->f20 = second;
    dst->f0 = src->f8;
    dst->f2 = src->fC;
    dst->f1C = first;
    dst->f40 = context;
    dst->name = src->name;
    kind = src->f60;
    extra = src->f6C;
    dst->f24 = kind;
    dst->f38 = extra;
    dst->id = *(LongId *)&src->id;
    dst->f24 = src->f60;
    if (src->f60 == 2) {
        dst->f24 = 5;
    }
    *(Id *)&dst->id = src->id;
    dst->f38 = src->f6C;
    if (src->f70 != 0) {
        s32 count = src->f74;
        void *data = src->f78;

        dst->f3C = count;
        dst->f40 = data;
        dst->key = src->key;
        dst->f4 = src->f9C;
    }
    return 0;
}
