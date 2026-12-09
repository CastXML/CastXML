namespace start {
template <class T> struct Box {
  Box(int);
};
explicit Box(int) -> Box<long>;
template <class U> Box(U*) -> Box<U>;

template <class T> struct Other {
  Other(T);
};
using Inferred = decltype(Other(1));
}
