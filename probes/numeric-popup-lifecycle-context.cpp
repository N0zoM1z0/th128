namespace th128 {
struct NumericPopupPanel;
NumericPopupPanel *CreateNumericPopupPanel();
}

extern "C" void *__stdcall NumericPopupLifecycleProbe()
{
    return th128::CreateNumericPopupPanel();
}
