/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Ent;

extern Ent *D_1A60A4;
extern Ent *D_1A60AC;

/* Removes a SIF command handler; a negative command id selects the system table. */
void sif_remove_cmd_handler(s32 command) {
    if (command < 0) {
        D_1A60A4[command & 0x7FFFFFFF].f0 = 0;
    } else {
        D_1A60AC[command].f0 = 0;
    }
}
