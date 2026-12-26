#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 work_buffer_override;

/* Sets the override address for the work buffer; zero removes it. */
void work_buffer_set_override(s32 address) {
    work_buffer_override = address;
}
