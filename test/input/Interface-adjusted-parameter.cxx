namespace start {
struct Owner;
using Plain = int (Owner::*)(int*, int const*) const & noexcept;
using Written = int (Owner::*)(int* const, int const* const) const & noexcept;
using Changed = int (Owner::*)(int const*, int const*) const & noexcept;
using Callback = void (*)(int* const);
void consume(int* const pointer, int* const& reference);
}
