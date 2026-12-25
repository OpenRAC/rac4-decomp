/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001349F8 (NTSC-U func_001349F8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libmpeg: walk the extension and user data start codes (0x1B5 / 0x1B2); 2.9-ee-991111 */
typedef struct { u8 pad[0x878]; s32 f878; } MpegDecoder;
typedef struct { void (*f0[11])(MpegDecoder *); } ExtensionTable;

extern void func_001412A8(MpegDecoder *);
extern void func_001412A0(MpegDecoder *);
extern void func_00141140(MpegDecoder *, s32);
extern s32 func_0013EEB0(MpegDecoder *, s32);
extern u32 mpeg_get_bits(MpegDecoder *, s32);
extern u8 D_001954D0[];

static __inline__ void func_00140F38_a(MpegDecoder *p) {
    func_001412A8(p);
    while (func_0013EEB0(p, 0x18) != 1) {
        if (p->f878 != 0) {
            break;
        }
        func_00141140(p, 8);
    }
}

/* Consumes the extension and user data sections that follow a header, dispatching each extension
   to the handler for its id (ids above 10 use entry 0). */
void mpeg_extension_and_user_data(MpegDecoder *p) {
    ExtensionTable handlers = *(ExtensionTable *)D_001954D0;
    s32 start_code;

    func_00140F38_a(p);
    while ((start_code = func_0013EEB0(p, 0x20)) == 0x1B5 || start_code == 0x1B2) {
        if (start_code == 0x1B5) {
            u32 n;
            func_001412A0(p);
            n = mpeg_get_bits(p, 4);
            n = n > 10 ? 0 : n;
            handlers.f0[n](p);
            func_00140F38_a(p);
        } else {
            func_001412A0(p);
            func_00140F38_a(p);
        }
    }
}
