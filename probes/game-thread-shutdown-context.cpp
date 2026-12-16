#include "GameThreadShutdown.hpp"
#include "SoundManager.hpp"
#include "AnmResource.hpp"

extern "C" int __stdcall GameShutdownProbe(th128::FrameThreadState *frame,
    SoundManager *sound, int command, int parameter, const char *filename,
    AnmResource *resource, const ZunVec3 *position, int script, int state, unsigned int flags) {
    sound->EnqueueBgmCommand(command, parameter, filename);
    AnmId created = resource->CreateVmByScript(script, position, state, flags);
    th128::ShutdownGameThread(frame);
    return created.id;
}
