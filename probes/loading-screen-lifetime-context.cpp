namespace th128 {
void DestroyLoadingScreenThreadInPlace();
}

typedef void (*LoadingScreenCleanupRoutine)();

extern "C" LoadingScreenCleanupRoutine __stdcall LoadingScreenLifetimeProbe()
{
    return th128::DestroyLoadingScreenThreadInPlace;
}
