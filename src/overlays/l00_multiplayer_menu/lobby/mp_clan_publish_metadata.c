#include "common.h"
#include "names/core.h"
#include "names/levels.h"

// Fill a 256-byte buffer with `mp_clan_format_metadata` and pass it with +0x0 to `net_clan_publish_metadata_and_wait`.

typedef struct Clan {
    s32 id;
} Clan;

extern void mp_clan_format_metadata(u8 *arg0);
extern s32 net_clan_publish_metadata_and_wait(s32 arg0, u8 *arg1);

/* Formats the clan's tag metadata into a 256-byte string and publishes it for the clan id. */
s32 mp_clan_publish_metadata(Clan *clan) {
    u8 buf[0x100];

    mp_clan_format_metadata(buf);
    return net_clan_publish_metadata_and_wait(clan->id, buf);
}
