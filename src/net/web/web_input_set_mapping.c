#include "common.h"
#include "names/net.h"
/* Sets the 26 action codes of an input mapping from `codes`, or to the default pad button bits
   when it is null. */
void web_input_set_mapping(void *input, void *codes)
{
  s32 word;
  if (codes != NULL)
  {
    word = (s32) (*((s32 *) (((s8 *) codes) + 0)));
    *((s32 *) (((s8 *) input) + 8)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 4)));
    *((s32 *) (((s8 *) input) + 0xC)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 8)));
    *((s32 *) (((s8 *) input) + 0x10)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0xC)));
    *((s32 *) (((s8 *) input) + 0x14)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x10)));
    *((s32 *) (((s8 *) input) + 0x18)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x14)));
    *((s32 *) (((s8 *) input) + 0x1C)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x18)));
    *((s32 *) (((s8 *) input) + 0x20)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x1C)));
    *((s32 *) (((s8 *) input) + 0x24)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x20)));
    *((s32 *) (((s8 *) input) + 0x28)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x24)));
    *((s32 *) (((s8 *) input) + 0x2C)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x28)));
    *((s32 *) (((s8 *) input) + 0x30)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x2C)));
    *((s32 *) (((s8 *) input) + 0x34)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x30)));
    *((s32 *) (((s8 *) input) + 0x38)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x34)));
    *((s32 *) (((s8 *) input) + 0x3C)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x38)));
    *((s32 *) (((s8 *) input) + 0x40)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x3C)));
    *((s32 *) (((s8 *) input) + 0x44)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x40)));
    *((s32 *) (((s8 *) input) + 0x48)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x44)));
    *((s32 *) (((s8 *) input) + 0x4C)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x48)));
    *((s32 *) (((s8 *) input) + 0x50)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x4C)));
    *((s32 *) (((s8 *) input) + 0x54)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x50)));
    *((s32 *) (((s8 *) input) + 0x58)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x54)));
    *((s32 *) (((s8 *) input) + 0x5C)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x58)));
    *((s32 *) (((s8 *) input) + 0x60)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x5C)));
    *((s32 *) (((s8 *) input) + 0x64)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x60)));
    *((s32 *) (((s8 *) input) + 0x68)) = word;
    word = (s32) (*((s32 *) (((s8 *) codes) + 0x64)));
    *((s32 *) (((s8 *) input) + 0x6C)) = word;
    return;
  }
  *((s32 *) (((s8 *) input) + 8)) = 0x1000;
  *((s32 *) (((s8 *) input) + 0xC)) = 0x4000;
  *((s32 *) (((s8 *) input) + 0x10)) = 0x8000;
  *((s32 *) (((s8 *) input) + 0x14)) = 0x2000;
  *((s32 *) (((s8 *) input) + 0x18)) = 0x20000;
  *((s32 *) (((s8 *) input) + 0x1C)) = 0x20000;
  *((s32 *) (((s8 *) input) + 0x20)) = 0x20000;
  *((s32 *) (((s8 *) input) + 0x24)) = 0x20000;
  *((s32 *) (((s8 *) input) + 0x28)) = 0x10000;
  *((s32 *) (((s8 *) input) + 0x2C)) = 0x10000;
  *((s32 *) (((s8 *) input) + 0x30)) = 0x10000;
  *((s32 *) (((s8 *) input) + 0x34)) = 0x10000;
  *((s32 *) (((s8 *) input) + 0x38)) = 4;
  *((s32 *) (((s8 *) input) + 0x3C)) = 8;
  *((s32 *) (((s8 *) input) + 0x40)) = 1;
  *((s32 *) (((s8 *) input) + 0x44)) = 2;
  *((s32 *) (((s8 *) input) + 0x48)) = 0x40;
  *((s32 *) (((s8 *) input) + 0x4C)) = 0x10;
  *((s32 *) (((s8 *) input) + 0x50)) = 0x40;
  *((s32 *) (((s8 *) input) + 0x54)) = 0x20;
  *((s32 *) (((s8 *) input) + 0x58)) = 0x10;
  *((s32 *) (((s8 *) input) + 0x5C)) = 0x80;
  *((s32 *) (((s8 *) input) + 0x60)) = 4;
  *((s32 *) (((s8 *) input) + 0x64)) = 1;
  *((s32 *) (((s8 *) input) + 0x68)) = 2;
  *((s32 *) (((s8 *) input) + 0x6C)) = 0x10;
}
