namespace start {
struct Event;

template <class T> T&& first(T& value) noexcept(sizeof(T*) > 0);
template <class T> T&& equivalent(T& value) noexcept(sizeof(T*) != 0);
template <class T> T&& throwing(T& value) noexcept(sizeof(T*) == 0);

extern template Event&& first<Event>(Event&);
extern template Event&& equivalent<Event>(Event&);
extern template Event&& throwing<Event>(Event&);

using First = decltype(&first<Event>);
using Equivalent = decltype(&equivalent<Event>);
using Throwing = decltype(&throwing<Event>);
}
