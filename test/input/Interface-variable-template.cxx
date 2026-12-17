namespace start {
template <class T, int N>
constexpr int width = N;
template <class T, int N>
constexpr int width<T*, N> = 13;
template <>
constexpr int width<int, 2> = 7;
constexpr int selected = width<int*, 4>;
}
