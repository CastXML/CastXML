module;
#include "Interface-module-global.h"

export module contract;
export int direct();
int internal();
export
{
  namespace nested {
  int from_block();
  }
  struct Record
  {
  };
}

module :private;
int in_private_fragment();
