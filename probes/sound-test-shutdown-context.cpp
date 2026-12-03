namespace th128 {
void DestroySoundTest();
}

extern "C" void __stdcall SoundTestShutdownProbe()
{
    th128::DestroySoundTest();
}
