/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef enum { MODE_0, MODE_1 } Mode;
typedef struct { s32 v[18]; } Blk48;
typedef struct { s32 v[8]; } Blk32;

typedef struct {
    s32 application_id;
    u8 pad4[0x3C];
    s32 f40[2];
    Blk48 f48;
    Blk32 f90;
} Rec;

typedef struct {
    s32 magic;
    u8 name[0x10];
    Mode f14;
    s32 f18;
    u8 pad1C[0x34 - 0x1C];
    s32 f34[2];
    Blk48 f3C;
    Blk32 f84;
} Msg;

extern void *libc_memset(void *, s32, s32);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern s32 dme_get_local_address_record(void *, void *);
extern s8 dme_version_format[];
extern Rec *dme_runtime[];

/* Builds the 0xA4-byte message with the library version 2.10.104, the application id, the local
   address and settings copied from the runtime. Probably the LAN query. Returns 0 or the address
   error. */
s32 dme_build_local_info(Msg *query, void *peer) {
    s32 a;
    s32 b;
    s32 r;

    libc_memset(query, 0, 0xA4);
    query->magic = 0x020A0068;
    libc_sprintf((s8 *)query + 4, dme_version_format, 2, 0xA, 0x68);
    query->f14 = 1;
    query->f18 = dme_runtime[0]->application_id;
    r = dme_get_local_address_record((u8 *)query + 0x1C, peer);
    if (r != 0) return r;
    a = dme_runtime[0]->f40[0];
    b = dme_runtime[0]->f40[1];
    query->f34[0] = a;
    query->f34[1] = b;
    __builtin_memcpy(query->f34, dme_runtime[0]->f40, 8);
    __builtin_memcpy(&query->f3C, &dme_runtime[0]->f48, sizeof(query->f3C));
    __builtin_memcpy(&query->f84, &dme_runtime[0]->f90, sizeof(query->f84));
    return 0;
}
