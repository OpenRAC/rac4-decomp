#ifndef PAL_RPC_REQUEST_H
#define PAL_RPC_REQUEST_H

#include "common.h"

s32 func_0012A718(void *client, s32 command, u32 mode,
                  const void *send, s32 sendSize,
                  void *receive, s32 receiveSize,
                  void (*complete)(void *), void *argument);

#endif
