#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int gui_sprite_type;
typedef struct GuiElementVtable {
    char p[20];
    int (*is_type)(void *, int);
} GuiElementVtable;
typedef struct GuiElement {
    char p[8];
    GuiElementVtable *vtable;
} GuiElement;
/* Return the object if its virtual predicate succeeds. */
void *gui_sprite_cast(GuiElement *p)
{
    if (p && p->vtable->is_type(p, gui_sprite_type))
        return p;
    return 0;
}
