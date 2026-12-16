template <class... T>
struct Pick
{
  using Selected = T...[0];
};

namespace start {
template <class... T>
using First = T...[0];
template <class... T>
void accept(T...[0]);
using Int = Pick<int, long>::Selected;
using Long = Pick<long, int>::Selected;
}
