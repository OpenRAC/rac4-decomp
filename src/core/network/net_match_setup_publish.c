#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 D_001723B8[];
extern s32 net_object_release_ownership_locked(s32);
extern s32 net_object_send_state_locked(s32, s32);

typedef struct {
    u8 pad[0x1C0];
    s32 net_object;
} Type1;

Type1 *match_setup = 0;

// If D_001723B8 is zero, call `net_object_send_state_locked`(-1, `match_setup`->f1C0) and then
// `net_object_release_ownership_locked`(`match_setup`->f1C0); otherwise do nothing.
void net_match_setup_publish(void) {
    if (D_001723B8[0] == 0) {
        net_object_send_state_locked(-1, match_setup->net_object);
        net_object_release_ownership_locked(match_setup->net_object);
    }
}
