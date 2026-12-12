#ifndef RAC4_NET_ADDRESS_H
#define RAC4_NET_ADDRESS_H

#include "common.h"

/* Convert an address through the network object's callback at 0x64. */
s32 func_01EA8C68(void *out, const void *address);

#endif
