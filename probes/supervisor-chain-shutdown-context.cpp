namespace th128 {
struct ChainShutdownView;
void __stdcall DestroyChainInPlace(ChainShutdownView *owner);
}

extern "C" void __stdcall ChainShutdownProbe(th128::ChainShutdownView *chain)
{
    th128::DestroyChainInPlace(chain);
}
