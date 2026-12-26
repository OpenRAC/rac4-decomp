#include "common.h"
#include "names/levels.h"

/* Always returns 0; the text and box drawing functions use it as a test that hides them when
   nonzero. */
s32 mp_text_is_hidden(void) {
    return 0;
}
