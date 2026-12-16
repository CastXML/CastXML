namespace start {
template <class T>
class X;
template <class T>
class X
{
public:
  void f(int);
  void f(long);
  X(T);
  ~X();
  explicit operator bool() const;
  int operator()(int) const;
  template <class U>
  U adapt(T, U);

private:
  static T convert(T);
};
template <class T>
constexpr T identity(T t)
{
  return t;
}
}
