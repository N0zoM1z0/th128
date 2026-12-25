// The file opener, the VM factory and the BGM starter have other callers in the
// game that pass different arguments, so none may be propagated into them.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"
#include "../src/FileSystem.hpp"
#include "../src/OpusWave08.hpp"

int CbeInit445330();

unsigned char *(__stdcall *volatile g_OpenPathProbe)(const char *, int *, int);

struct CreateVmProbeInput
{
    AnmResource *resource;
    const ZunVec3 *position;
    int script;
    int layer;
    unsigned int flags;
};

CreateVmProbeInput *volatile g_CreateVmProbeInput;
unsigned int g_CreateVmProbeId;

extern "C" int __stdcall TitleMusicRoomProbe()
{
    g_OpenPathProbe = FileSystem::OpenPath;
    const CreateVmProbeInput *const input = g_CreateVmProbeInput;
    g_CreateVmProbeId = input->resource->CreateVmByScript(
        input->script, input->position, input->layer, input->flags).id;
    th128::Ow8BgmPlayHeard(input->script, input->layer);
    return CbeInit445330() + (g_OpenPathProbe("probe", 0, 0) != 0);
}
