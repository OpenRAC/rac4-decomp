/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u64 d[11];
} Blob;

extern Blob D_00173840;
extern Blob net_game_settings;

/* Restores the game settings from the second copy kept at D_00173840. */
void func_00160870(void) {
    net_game_settings = D_00173840;
}
