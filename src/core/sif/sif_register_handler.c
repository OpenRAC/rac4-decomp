/* cflags: -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    void *receiveBuffer;
    void *workBuffer;
    s32 destination;
    void *systemHandlers;
    s32 systemCount;
    s32 userHandlers;
    s32 userCount;
    s32 *registers;
} SifCommandState;
extern SifCommandState sif_cmd_state;
typedef struct { s32 callback; s32 argument; void *globalPointer; } SifCommandHandler;

/* sif_register_handler: Install callback and argument for command with the current global
 * pointer. The high bit selects the system table. */
void sif_register_handler(s32 command, s32 callback, s32 argument) {
    if (command < 0) {
        u32 index = command & 0x7FFFFFFF;
        SifCommandHandler *handlers = sif_cmd_state.systemHandlers;
        handlers[index].callback = callback;
        handlers[index].argument = argument;
        ((SifCommandHandler *)sif_cmd_state.systemHandlers)[index].globalPointer = CpuGetGp();
    } else {
        SifCommandHandler *handlers = (SifCommandHandler *)sif_cmd_state.userHandlers;
        handlers[command].callback = callback;
        handlers[command].argument = argument;
        ((SifCommandHandler *)sif_cmd_state.userHandlers)[command].globalPointer = CpuGetGp();
    }
}
