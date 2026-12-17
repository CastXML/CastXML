template <class T>
struct Box
{
};
template <class T>
struct Box<T*>
{
};
template <class T>
struct Box<T const&>
{
};
template <>
struct Box<char>
{
};

namespace start {
using Selected = Box<int*>;
using Primary = Box<int>;
using Explicit = Box<char>;
static_assert(sizeof(Selected) + sizeof(Primary) + sizeof(Explicit) > 0, "");
}
