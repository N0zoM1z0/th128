#include "PlayerOptionVm.hpp"

namespace th128 {
AnmId PlayerOptionVmView::GetOptionPrimaryVm(int index) const
{
    return options[index].primaryVm;
}
}
