/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * SIZE ours 280 / disc 284.
 * The initialized four-byte callback prefix avoids forwarding indeterminate header bytes. The
 * two span append paths still use different temporaries and count loads. The output callback
 * may write only half of the prefix or return without writing it, so omitting the
 * initialization would require a consumer-domain proof. The callback table and request layouts
 * remain provisional.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED2678 nonmatching/pal/net/func_01ED2678.c --diff
 */
#include "common.h"

typedef struct Type1 {
    char pad0[0x404];
    u32 f404;
    char pad408[0x58];
    u32 f460;
    char pad464[0x10];
    s32 f474;
} Sess;

typedef struct {
    char pad0[0x14];
    s32 (*f14)(s32, u16 *);
} Api;

typedef struct {
    union {
        u32 word;
        u16 halfwords[2];
    } f0;
    u32 f4;
} Header;

typedef struct {
    void *base;
    s32 size;
} Buffer;

typedef struct {
    Buffer entries[8];
    s32 total;
    s32 count;
} BufferList;

extern Api *D_00167F3C;
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA0EB8(s8, u8 *, u8 *, void *);

// Sends a two-buffer endpoint request with a mode selected by the flag.
void func_01ED2678(Sess *s, u16 endpoint, s32 flag)
{
    Header header;
    u8 mode[2];
    u32 request[12];
    BufferList list;
    Buffer *entries;
    s32 *length;
    s32 count;
    u8 code;

    header.f0.word = 0;
    D_00167F3C->f14(s->f474, &header.f0.halfwords[0]);
    header.f4 = s->f404;
    code = 0x1D;
    if (flag == 0) {
        code = 0x1C;
    }
    mode[1] = code;
    entries = list.entries;
    length = &entries[0].size;
    list.count = 0;
    list.total = 0;
    mode[0] = 0;
    *length = sizeof(header);
    entries[0].base = &header;
    count = list.count + 1;
    list.total += sizeof(header);
    list.count = count;
    if (count < 8) {
        entries[count].size = sizeof(mode);
        entries[count].base = mode;
        list.total += sizeof(mode);
        list.count += 1;
    }
    func_0011A518(request, 0, sizeof(request));
    request[1] = endpoint;
    request[11] = s->f460;
    func_01EA0EB8(0x50, (u8 *)s, (u8 *)request, entries);
}
