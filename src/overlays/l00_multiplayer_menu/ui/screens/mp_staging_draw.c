#include "common.h"
#include "names/levels.h"

// Call func_L00_0071B690, then method +0x1C of the object at +0x268.

typedef struct Type3 Type3;

typedef struct Type2 {
    char _p0[0x1C];
    void (*f1C)(Type3 *arg0);
} Type2;

struct Type3 {
    char _p0[0x58];
    Type2 *f58;
};

typedef struct Type1 {
    char _p0[0x740];
    Type3 *text_entry;
} Type1;

extern void func_L00_0071B690(Type1 *arg0);

/* Draws the staging screen: the common menu drawing, then the text entry widget at +0x740. */
void mp_staging_draw(Type1 *screen) {
    Type3 *text_entry;

    func_L00_0071B690(screen);
    text_entry = screen->text_entry;
    text_entry->f58->f1C(text_entry);
}
