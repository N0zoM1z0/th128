// The replay writer, the stage stamp, the VM factory and the BGM starters have
// other callers in the game that pass different arguments, so none of the
// constants of the two title name pages may be propagated into them.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"
#include "../src/OpusWave02.hpp"
#include "../src/OpusWave08.hpp"
#include "../src/ReplayFile.hpp"

int CbeInit445330();

struct NamePagesProbeInput
{
    AnmResource *resource;
    const ZunVec3 *position;
    int script;
    int layer;
    unsigned int flags;
    const char *path;
    const th128::ReplayPlayerName *name;
};

NamePagesProbeInput *volatile g_NamePagesProbeInput;
unsigned int g_NamePagesProbeId;

extern "C" int __stdcall TitleNamePagesProbe()
{
    const NamePagesProbeInput *const input = g_NamePagesProbeInput;
    g_NamePagesProbeId = input->resource->CreateVmByScript(
        input->script, input->position, input->layer, input->flags).id;
    th128::Ow8PlayBgmFile(input->script, input->path);
    th128::Ow8BgmPlayHeard(input->script, input->layer);
    th128::Ow2StampReplayStage(input->layer);
    return CbeInit445330() + input->name->SaveReplay(input->path, input->script);
}
