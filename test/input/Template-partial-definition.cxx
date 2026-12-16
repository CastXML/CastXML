namespace start {
template <class T>
class Access
{
};
template <class T>
struct Base
{
};
template <class T>
struct Owner
{
};
template <class T>
  requires(sizeof(T) > 1)
struct Owner<T*> : public Base<T>
{
  template <class U>
  friend class Access;
  T field;
  unsigned flag : 1;
  union
  {
    T first;
    T second;
  };
};
template <class T>
  requires(sizeof(T) == 1)
struct Owner<T*>
{
};
template <class T>
struct Owner<T const*>;
}
