namespace start {
template <class T>
concept Wide = sizeof(T) > 2;

template <class T>
struct Box
{
  explicit(sizeof(T) > 4) Box(T);
  void run()
    requires Wide<T>;
  template <class U>
    requires Wide<U>
  void run(U)
    requires(sizeof(U) >= sizeof(T));
};

struct Concrete
{
  explicit(false) Concrete(int);
};
}
