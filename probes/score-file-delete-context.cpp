#include "../src/ReplayScoreWave.hpp"
namespace th128 { RswScoreFile *DeleteScoreFile(RswScoreFile *file); }
extern "C" void __stdcall ScoreFileCleanupProbe(th128::RswScoreFile *file);
extern "C" void __stdcall ScoreFileDeleteProbe(th128::RswScoreFile *file)
{
    th128::DeleteScoreFile(file);
    ScoreFileCleanupProbe(file + 1);
}
