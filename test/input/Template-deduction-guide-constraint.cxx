namespace start {
template <class T>
concept Small = sizeof(T) <= 4;
template <class T>
struct Box
{
  Box(T);
};

template <class T>
  requires Small<T>
explicit(sizeof(T) > 1) Box(T) -> Box<T>;
}
