using Plain = void (*)();
using NonThrowing = void (*)() noexcept;
using NoexceptTrue = void (*)() noexcept(true);
using NoexceptFalse = void (*)() noexcept(false);
using NoexceptInThrowSyntax = void (*)() throw();

struct Receiver;
using NonThrowingMethod = void (Receiver::*)() const noexcept;

namespace start {
using ::Plain;
using ::NonThrowing;
using ::NoexceptTrue;
using ::NoexceptFalse;
using ::NoexceptInThrowSyntax;
using ::NonThrowingMethod;
}
