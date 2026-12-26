#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 net_retained_client_is_set(void);
extern u8 local_match_setup_short[];
void *match_setup = 0;

// Clears `match_setup` unless `net_retained_client_is_set` returns nonzero and `match_setup` already points at `local_match_setup_short`.
void net_match_setup_detach(void) {
    if (net_retained_client_is_set() == 0 || match_setup != local_match_setup_short) {
        match_setup = 0;
    }
}
