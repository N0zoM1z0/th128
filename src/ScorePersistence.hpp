#pragma once

namespace th128 {

int SaveMotherScores();

// Independently reviewed three-stack-argument boundary at 0x00450560.
unsigned char *__stdcall CompressScoreData(const unsigned char *data, int size,
                                          unsigned int *packedSize);

} // namespace th128
