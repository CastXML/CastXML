namespace start {
inline namespace v1 {
template <class T, int N = 4>
struct Box
{
  T data[N];
};
Box<int> object;
}
}
