/* cflags: -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "cpu.h"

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
extern SifCommandState D_001A6098;
typedef struct { s32 callback; s32 argument; void *globalPointer; } SifCommandHandler;

/* sif_register_handler: Install callback and argument for command with the current global
 * pointer. The high bit selects the system table. */
void func_00129918(s32 command, s32 callback, s32 argument) {
    if (command < 0) {
        u32 index = command & 0x7FFFFFFF;
        SifCommandHandler *handlers = D_001A6098.systemHandlers;
        handlers[index].callback = callback;
        handlers[index].argument = argument;
        ((SifCommandHandler *)D_001A6098.systemHandlers)[index].globalPointer = CpuGetGp();
    } else {
        SifCommandHandler *handlers = (SifCommandHandler *)D_001A6098.userHandlers;
        handlers[command].callback = callback;
        handlers[command].argument = argument;
        ((SifCommandHandler *)D_001A6098.userHandlers)[command].globalPointer = CpuGetGp();
    }
}
