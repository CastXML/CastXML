#if defined(_WIN32)
#  define CALL_ABI __attribute__((sysv_abi))
#else
#  define CALL_ABI __attribute__((ms_abi))
#endif

namespace start {
extern "C" long version() asm("public_v2");
extern "C" int data asm("public_data");
__attribute__((visibility("hidden"))) void private_symbol();
#if !defined(_WIN32)
__attribute__((weak)) int weak_symbol();
#endif

using Callback = int(CALL_ABI*)(int);
struct Receiver
{
};
using DataPointer = int Receiver::*;
using MethodPointer = void (Receiver::*)();
struct Forward;
using ForwardPointer = int Forward::*;

struct Member
{
  Member() noexcept(false);
};
struct NotNothrow
{
  Member member;
};
struct Aggregate
{
  int value;
};
struct NonAggregate
{
  int value;
  NonAggregate() {}
};
}
