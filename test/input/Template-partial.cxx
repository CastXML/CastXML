namespace start {
template <class T, int N>
struct Box
{
};
template <class T>
struct Box<T*, 2>;
template <class T>
struct Box<T*, 2>
{
};
template <class T>
struct Box<T const&, 3>
{
};
}
