// The finisher runs from the enemy script dispatcher.
namespace th128 { void FinishRecordedStage(); }

extern "C" void __stdcall RecordedStageEndProbe(int count)
{
    for (int i = 0; i < count; ++i)
        th128::FinishRecordedStage();
}
