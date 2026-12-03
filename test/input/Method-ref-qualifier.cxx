namespace start {
struct Receiver
{
  void direct() &;
  void direct() &&;
  void unqualified();
};

using LvalueMethod = void (Receiver::*)() &;
using RvalueMethod = void (Receiver::*)() &&;
using PlainMethod = void (Receiver::*)();
}
