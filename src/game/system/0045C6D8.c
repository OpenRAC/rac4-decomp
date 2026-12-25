#include "common.h"
#include "names/game_data.h"

extern s32 work_buffer_override;

/* Sets the override address for the work buffer; zero removes it. */
void func_0045C6D8(s32 address) {
    work_buffer_override = address;
}
