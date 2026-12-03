namespace start {
struct Receiver
{
  int call(int) const volatile & noexcept;
};
using Method = int (Receiver::*)(int) const volatile & noexcept;
}
