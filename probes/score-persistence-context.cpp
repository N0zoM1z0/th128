#include "ScorePersistence.hpp"
#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include "ScoreCipher.hpp"

extern "C" unsigned char *__stdcall ScorePersistenceProbe(
    int operation, const char *path, GameErrorContext *errors,
    unsigned char key, unsigned char *data, int size,
    unsigned char step, int blockSize, int limit) {
    if (operation == 0) {
        th128::SaveMotherScores();
        return data;
    }
    if (operation == 1) {
        FileSystem::OpenWriteStream(path);
        return data;
    }
    if (operation == 2) {
        errors->Fatal("%s", path);
        return data;
    }
    return th128::EncryptScoreBlocks(data, size, key, step, blockSize, limit);
}
