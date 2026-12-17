template <unsigned I, class... T>
using Pick = T...[I];

struct Owner
{
};

using SelectedFirst =
  Pick<0, int (Owner::*)(char) const&, int (Owner::*)(char) const & noexcept>;
using SelectedSecond = Pick<0 + 1, int (Owner::*)(char) const&,
                            int (Owner::*)(char) const & noexcept>;
using Table = SelectedFirst[2];
using TableRef = Table&&;
using First = TableRef&;
using Second = SelectedSecond&&;

auto first() -> First;
auto second() -> Second;
