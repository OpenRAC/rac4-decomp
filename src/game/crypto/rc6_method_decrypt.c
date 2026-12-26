#include "common.h"
#include "names/game.h"
typedef struct {
    u8 pad[8];
    void (*decrypt_handler)(void *);
} CipherObject;

// Calls the handler stored in the object, passing the object.
void rc6_method_decrypt(CipherObject *obj) {
    obj->decrypt_handler(obj);
}
