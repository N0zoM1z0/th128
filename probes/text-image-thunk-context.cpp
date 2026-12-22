// The forwarder has no caller in the game.
namespace th128 { bool __stdcall DestroyTextImageForwarder(); }

extern "C" int __stdcall TextImageThunkProbe()
{
    return th128::DestroyTextImageForwarder();
}
