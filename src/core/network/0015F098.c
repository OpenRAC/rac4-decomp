#include "common.h"
#include "names/resident_data.h"

extern u8 func_0015C770(void);
extern u8 D_2124F0[];
void *match_setup = 0;

// Clears `match_setup` unless func_0015C770 returns nonzero and `match_setup` already points at D_2124F0.
void func_0015F098(void) {
    if (func_0015C770() == 0 || match_setup != D_2124F0) {
        match_setup = 0;
    }
}
