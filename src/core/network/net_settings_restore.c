/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u64 d[11];
} Blob;

extern Blob net_game_settings_backup;
extern Blob net_game_settings;

/* Restores the game settings from the second copy kept at `net_game_settings_backup`. */
void net_settings_restore(void) {
    net_game_settings = net_game_settings_backup;
}
