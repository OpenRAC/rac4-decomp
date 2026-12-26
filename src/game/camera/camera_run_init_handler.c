#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    void (*init)(void *);
    s32 fc;
    s32 f10;
} CameraTypeHandlers;

extern CameraTypeHandlers camera_type_handlers[];

/* Calls the handler in `camera_type_handlers`'s entry for the halfword at offset 0x8C of arg0, if set. */
void camera_run_init_handler(void *arg0) {
    void (*temp)(void *);

    temp = camera_type_handlers[*(s16 *)((u8 *)arg0 + 0x8C)].init;
    if (temp != NULL) {
        temp(arg0);
    }
}
