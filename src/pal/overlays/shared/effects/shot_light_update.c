/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
typedef int s128 __attribute__((mode(TI)));
extern void moby_delete_pal(void *);
extern void callback_list_append_pal(void *, void (*)(), void *);
extern void shot_light_draw();
/* Updates a shot light: follows its source while the source has health, counts its age, and
   destroys it after 50 frames with a source or 20 without; until then queues its drawing. */
void shot_light_update(void *moby) {
    void *vars = *(void **)((char *)moby + 0xAC);
    void *source = *(void **)((char *)vars + 4);
    int age;
    if (source) {
        if (*(float *)((char *)source + 0x2E20) <= 0.0f)
            *(void **)((char *)vars + 4) = 0;
        else
            *(s128 *)((char *)moby + 0x10) = *(s128 *)((char *)source + 0xF0);
    }
    age = *(int *)vars + 1;
    *(int *)vars = age;
    if (*(void **)((char *)vars + 4)) {
        if (age >= 43) goto destroy;
        goto call;
    }
    if (age >= 18) {
    destroy:
        moby_delete_pal(moby);
        return;
    }
call:
    callback_list_append_pal(&draw_callbacks, shot_light_draw, moby);
}
