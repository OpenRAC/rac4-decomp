#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[0xA8];
    char *source_address;
    char padAC[0x34];
} LevelLoadState;
extern LevelLoadState level_load_state[];
extern char *D_0023AB10[];
extern int packet_buffer_size;
extern void level_header_load(void);
/* Loads the level header from entry `index` of the alternative source table, then restores the
   usual source pointer. */
void level_header_load_entry(int index)
{
    level_load_state[0].source_address = ((char **)((char *)level_load_state + 0xE0))[index];
    level_header_load();
    level_load_state[0].source_address = D_0023AB10[0] + packet_buffer_size;
}
