#include "BombFactory.hpp"
#include "BombStateInline.hpp"
#include "CleanBatchD.hpp"
#include "GuiCoreWave.hpp"

BombState *CreateBombState()
{
    BombState *bomb = new BombState();
    if (CbdReg407490(reinterpret_cast<CbdChainOwner *>(bomb)) != 0)
    {
        if (bomb != 0)
        {
            reinterpret_cast<th128::GcwEnemyFlagMgr *>(bomb)->Cleanup();
            delete bomb;
        }
        return 0;
    }
    return bomb;
}
