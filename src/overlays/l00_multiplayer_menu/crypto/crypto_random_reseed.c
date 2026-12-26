#include "common.h"
#include "names/levels.h"

// Call the handler at +0x8 with request 0x10 and arg1 by address, or return 0 when there is none.

typedef struct RandomGenerator RandomGenerator;

struct RandomGenerator {
    s32 f0;
    s32 f4;
    s32 (*ctrl)(RandomGenerator *arg0, s32 arg1, s32 *arg2);
};

/* Sends control request 0x10 with the value to the generator's callback. Returns 0 if there is
   none. */
s32 crypto_random_reseed(RandomGenerator *generator, s32 value) {
    s32 request_value = value;

    if (generator == 0 || generator->ctrl == 0) {
        return 0;
    }
    return generator->ctrl(generator, 0x10, &request_value);
}
