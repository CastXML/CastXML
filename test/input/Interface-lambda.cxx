namespace start {
struct Receiver
{
};
using Callback = decltype([](this Receiver const&, int n) { return n + 1; });
template <class T>
concept HasA = requires { typename T::A; };
using Constrained = decltype([]<class T>(this T&&, int n) -> int
                               requires HasA<T>
                             { return n; });
}
