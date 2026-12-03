namespace th128 {
struct ChainShutdownView;
void __stdcall DestroyChainInPlace(ChainShutdownView *owner);
ChainShutdownView *__stdcall DeleteChain(ChainShutdownView *owner);
}

extern "C" th128::ChainShutdownView *__stdcall ChainShutdownProbe(th128::ChainShutdownView *inPlace,
    th128::ChainShutdownView *allocated)
{
    th128::DestroyChainInPlace(inPlace);
    return th128::DeleteChain(allocated);
}
