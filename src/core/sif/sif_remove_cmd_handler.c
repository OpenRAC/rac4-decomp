/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 handler;
    s32 f4;
    s32 f8;
} SifCmdHandler;

extern SifCmdHandler *sif_system_cmd_handlers_ptr;
extern SifCmdHandler *sif_user_cmd_handlers_ptr;

/* Removes a SIF command handler; a negative command id selects the system table. */
void sif_remove_cmd_handler(s32 command) {
    if (command < 0) {
        sif_system_cmd_handlers_ptr[command & 0x7FFFFFFF].handler = 0;
    } else {
        sif_user_cmd_handlers_ptr[command].handler = 0;
    }
}
