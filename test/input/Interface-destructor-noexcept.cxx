namespace start {
struct ThrowingMember
{
  ~ThrowingMember() noexcept(false);
};

struct NonThrowing
{
  ~NonThrowing() {}
};

struct Throwing
{
  ThrowingMember member;
  ~Throwing() {}
};
}
