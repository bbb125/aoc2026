// `import ankerl.svector;`: module wrapper for ankerl::svector (Conan's svector
// package, header only, no upstream module). Same pattern as unordered_dense's
// own module unit. Exports the class, its comparison operators (found by ADL,
// so they must be exported too) and its std::erase / std::erase_if overloads.
module;

#include <ankerl/svector.h>

export module ankerl.svector;

export namespace ankerl
{
inline namespace ANKERL_SVECTOR_NAMESPACE
{
using ankerl::svector;
using ankerl::operator==;
using ankerl::operator!=;
using ankerl::operator<;
using ankerl::operator<=;
using ankerl::operator>;
using ankerl::operator>=;
}  // namespace ANKERL_SVECTOR_NAMESPACE
}  // namespace ankerl

export namespace std
{
using ::std::erase;
using ::std::erase_if;
}  // namespace std
