#include "common.h"
#include "names/levels.h"

// Fill a 256-byte buffer with func_L00_00767C60 and pass it with +0x0 to func_0015C0F8.

typedef struct Type1 {
    s32 f0;
} Type1;

extern void func_L00_00767C60(u8 *arg0);
extern void func_0015C0F8(s32 arg0, u8 *arg1);

/* Formats the clan's tag metadata into a 256-byte string and publishes it for the clan id. */
void mp_clan_publish_metadata(Type1 *clan) {
    u8 buf[0x100];

    func_L00_00767C60(buf);
    func_0015C0F8(clan->f0, buf);
}
