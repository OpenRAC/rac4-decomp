#include "ui_object.h"
#include "names/game.h"
#include "names/levels.h"

/* Creates a container element with id key on the current page through gui_container_create and
   returns its result. */
s32 gui_container_create_forward(u32 key)
{
    return gui_container_create(key);
}
