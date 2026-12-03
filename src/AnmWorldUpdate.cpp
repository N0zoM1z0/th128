#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th128 {

int UpdateWorldAnimationLists(AnmManager *manager)
{
    g_Supervisor.EnterCriticalSection(9);

    // Use the full render-list capacity even though only world layers are rebuilt here.
    AnmVm *tails[sizeof(manager->renderListHeads) / sizeof(manager->renderListHeads[0])];
    for (int i = 0; i < 31; ++i)
    {
        tails[i] = &manager->renderListHeads[i];
        tails[i]->drawListNext = 0;
    }

    for (AnmVmListNode *node = manager->worldVms; node != 0;)
    {
        AnmVm *vm = node->vm;
        AnmVmListNode *next = node->next;

        if ((vm->flags & 0x20000000U) != 0)
        {
            manager->CleanupVm(vm);
        }
        else if (vm->extraDataUpdateCallback != 0 &&
                 vm->extraDataUpdateCallback(vm) != 0)
        {
            manager->CleanupVm(vm);
        }
        else if (vm->Update() != 0)
        {
            manager->CleanupVm(vm);
        }
        else
        {
            tails[vm->scriptState]->drawListNext = vm;
            tails[vm->scriptState] = vm;
            vm->drawListNext = 0;
        }

        ++manager->updateCount;
        node = next;
    }

    g_Supervisor.LeaveCriticalSection(9);
    return 1;
}

} // namespace th128
