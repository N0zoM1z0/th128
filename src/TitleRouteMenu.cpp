#include "TitleChildVm.hpp"
#include "OpusWave08.hpp"
#include "ReplayInitBatch.hpp"

namespace th128 {
namespace {
const int kRouteDisplayRoot = 0xD2;
const int kExtraRoute = 3;

inline int RouteIndex(const TitleMenuChildVms &menu)
{
    return *reinterpret_cast<const int *>(menu.pad000 + 0x28);
}

// The early visibility writes inline the manager lookup; the two clear-count
// checks at the tail call the out-of-line owner instead.
__forceinline AnmVm *FindRouteRoot(AnmManager *manager, AnmId id)
{
    if (id.id == 0)
        return 0;
    for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next)
        if (node->vm->id == id.id)
            return node->vm;
    for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next)
        if (node->vm->id == id.id)
            return node->vm;
    return 0;
}

__forceinline void HideRouteSprite(AnmManager *manager, TitleMenuChildVms *menu, int scriptId)
{
    AnmId &id = menu->anmIds[kRouteDisplayRoot];
    AnmVm *root = FindRouteRoot(manager, id);
    if (root == 0)
        id.id = 0;
    Ow6FindChild(root, scriptId)->flags &= ~2U;
}

__forceinline const unsigned char *RouteScoreBytes()
{
    return g_Ow8ScoreFile->pad0000;
}

struct RouteScoreEntry
{
    int score;
    unsigned char unused;
    signed char lastDigit;
    unsigned char rest[0x13A];
};

// The two score banks alternate within each route; each bank has five ranks.
struct RouteScorePair
{
    RouteScoreEntry first[5];
    unsigned char restFirst[0x2C];
    RouteScoreEntry second[5];
    unsigned char restSecond[0x2C];
};

static_assert(sizeof(RouteScoreEntry) == 0x140, "score entry stride");
static_assert(sizeof(RouteScorePair) == 0xCD8, "score pair stride");

__forceinline const RouteScorePair &RouteScores(const TitleMenuChildVms &menu)
{
    return reinterpret_cast<const RouteScorePair *>(RouteScoreBytes() + 0x18)[RouteIndex(menu)];
}
}

// 0x0044A440: caller supplies the live title menu on the stack, RET 4.
__declspec(noinline) int __stdcall RefreshTitleRouteDisplay(TitleMenuChildVms *menu)
{
    const unsigned char *unlockFlags = RouteScoreBytes() + 0x337E;
    const unsigned int cleared = 0x10;
    if ((!(unlockFlags[0] & cleared) || !(unlockFlags[1] & cleared) ||
         !(unlockFlags[2] & cleared) || !(unlockFlags[3] & cleared) ||
         !(unlockFlags[4] & cleared) || !(unlockFlags[5] & cleared)) &&
        RouteIndex(*menu) == kExtraRoute)
    {
        for (int script = 0xB0; script < 0xD2; ++script)
            menu->ClearChildVisible(kRouteDisplayRoot, script);
        return 0;
    }

    for (int script = 0xB0; script < 0xD2; ++script)
        menu->SetChildVisible(script);

    AnmManager *const manager = g_AnmManager;
    if (g_RibGameState.rank != 0) HideRouteSprite(manager, menu, 0xB1);
    if (g_RibGameState.rank != 1) HideRouteSprite(manager, menu, 0xB2);
    if (g_RibGameState.rank != 2) HideRouteSprite(manager, menu, 0xB3);
    if (g_RibGameState.rank != 3) HideRouteSprite(manager, menu, 0xB4);

    if (RouteIndex(*menu) != 0)
    {
        HideRouteSprite(manager, menu, 0xB5);
        HideRouteSprite(manager, menu, 0xB6);
    }
    if (RouteIndex(*menu) != 1)
    {
        HideRouteSprite(manager, menu, 0xB7);
        HideRouteSprite(manager, menu, 0xB8);
    }
    if (RouteIndex(*menu) != 2)
    {
        HideRouteSprite(manager, menu, 0xB9);
        HideRouteSprite(manager, menu, 0xBA);
    }
    if (RouteIndex(*menu) != kExtraRoute)
        HideRouteSprite(manager, menu, 0xBB);
    else
    {
        HideRouteSprite(manager, menu, 0xBE);
        HideRouteSprite(manager, menu, 0xBF);
        HideRouteSprite(manager, menu, 0xC9);
        HideRouteSprite(manager, menu, 0xCA);
        HideRouteSprite(manager, menu, 0xCB);
        HideRouteSprite(manager, menu, 0xCC);
        HideRouteSprite(manager, menu, 0xCD);
        HideRouteSprite(manager, menu, 0xCE);
        HideRouteSprite(manager, menu, 0xCF);
        HideRouteSprite(manager, menu, 0xD0);
        HideRouteSprite(manager, menu, 0xD1);
        HideRouteSprite(manager, menu, 0xB0);
        menu->ClearChildVisible(kRouteDisplayRoot, 0xB1);
        menu->ClearChildVisible(kRouteDisplayRoot, 0xB2);
        menu->ClearChildVisible(kRouteDisplayRoot, 0xB3);
        menu->ClearChildVisible(kRouteDisplayRoot, 0xB4);
    }

    const int difficulty = RouteIndex(*menu) == kExtraRoute ? 4 : g_RibGameState.rank;
    int score = RouteScores(*menu).first[difficulty].score;
    int divisor = 10000000;
    int started = 0;
    int script = 0xC0;
    int remaining = 8;
    do
    {
        if (score >= divisor)
            started = 1;
        if (started == 1)
            menu->SetChildSprite(script, score / divisor % 10 + 0x99);
        else
            menu->ClearChildVisible(kRouteDisplayRoot, script);
        divisor /= 10;
        ++script;
    } while (--remaining != 0);
    menu->SetChildSprite(0xC8, RouteScores(*menu).first[difficulty].lastDigit + 0x99);
    if (*reinterpret_cast<const int *>(
            RouteScoreBytes() + RouteIndex(*menu) * 0xCD8 + 0x660 + difficulty * 4) == 0)
        Ow6FindChild(Ow6ResolveVm(&menu->anmIds[kRouteDisplayRoot]), 0xBD)->flags &= ~2U;

    if (RouteIndex(*menu) != kExtraRoute)
    {
        score = RouteScores(*menu).second[difficulty].score;
        divisor = 10000000;
        started = 0;
        int script = 0xC9;
        int secondRemaining = 8;
        do
        {
            if (score >= divisor)
                started = 1;
            if (started == 1)
                menu->SetChildSprite(script, score / divisor % 10 + 0x99);
            else
                menu->ClearChildVisible(kRouteDisplayRoot, script);
            divisor /= 10;
            ++script;
        } while (--secondRemaining != 0);
        menu->SetChildSprite(0xD1, RouteScores(*menu).second[difficulty].lastDigit + 0x99);
        if (*reinterpret_cast<const int *>(
                RouteScoreBytes() + RouteIndex(*menu) * 0xCD8 + 0xCCC + difficulty * 4) == 0)
            Ow6FindChild(Ow6ResolveVm(&menu->anmIds[kRouteDisplayRoot]), 0xBF)->flags &= ~2U;
    }
    return 0;
}
}
