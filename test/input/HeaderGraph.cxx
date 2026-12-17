#include "HeaderGraph.h"

namespace start {
int state;
int handler(int n)
{
  return n;
}
int (*slot)(int) = &handler;
void register_slot(int (*cb)(int));

struct Object
{
  explicit Object(int);
  virtual int method();
};

int entry(Object& object, int (*callback)(int))
{
  Object local(helper());
  register_slot(handler);
  slot = &handler;
  return state + object.method() + object.Object::method() + callback(1) +
    slot(2);
}

template <class T>
int pattern(T& object)
{
  return object.apply();
}

int empty()
{
  return 0;
}
}
