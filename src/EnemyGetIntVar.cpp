#include "EnemyGetFloatVar.hpp"
#include "AnmHelpers.hpp"
#include "OpusWave02.hpp"
#include "OpusWave16.hpp"
#include <math.h>

namespace th128 {

struct EgfGameplayState {
    unsigned char unknown00[0x74];
    int replay;
};

extern EgfGameplayState *g_EgfGameplayState; // 0x004B8954
extern Ow2Gauge g_EnemyVarGauge;             // 0x004B4CC0

float EgfVec3::DistanceTo(const EgfVec3 *other) const {
    return sqrtf((x - other->x) * (x - other->x) +
                 (y - other->y) * (y - other->y));
}

int EgfEnemy::GetIntVar(int varId) {
    const EgfEnemy *enemy = this;
    switch (varId) {
    case -10000:
        return g_Ow16Rng.GetU32() & 0x7FFFFFFF;
    case -9999:
        return (int)g_Ow16Rng.GetFloat();
    case -9987:
        return (int)g_Ow16Rng.GetFloatSigned();
    case -9997:
    case -9977:
        return (int)pos.x;
    case -9995:
    case -9975:
        return (int)pos2.x;
    case -9994:
    case -9974:
        return (int)pos2.y;
    case -9993:
    case -9973:
        return (int)pos3.x;
    case -9992:
    case -9972:
        return (int)pos3.y;
    case -9991:
        return (int)g_EgfPlayer->pos.x;
    case -9990:
        return (int)g_EgfPlayer->pos.y;
    case -9988:
        return field1438;
    case -9986:
        return (flags >> 25) & 1;
    case -9971:
        return (int)speed1;
    case -9970:
        return (int)speed2;
    case -9958:
        return (int)atan2f(vel.y, vel.x);
    case -9969:
        return (int)angle1;
    case -9968:
        return (int)angle2;
    case -9967:
        return (int)field1250;
    case -9966:
        return (int)field1284;
    case -9965:
        return (int)g_EgfPlayer->pos.x;
    case -9964:
        return (int)g_EgfPlayer->pos.y;
    case -9963:
        return (int)g_EgfEnemyManager->boss->pos.x;
    case -9962:
        enemy = g_EgfEnemyManager->boss;
        // fall through to the Y read with the replacement receiver
    case -9996:
    case -9976:
        return (int)enemy->pos.y;
    case -9961:
        return AnmHelpers::ResolveVmIdPtr(&primaryAnimation)->anmScriptIndex;
    case -9960:
        return g_EgfField4B4D30;
    case -9959:
        return g_EgfDifficulty;
    case -9954:
        return field5004;
    case -9953:
        return g_EgfDifficulty == 0;
    case -9952:
        return g_EgfDifficulty == 1;
    case -9951:
        return g_EgfDifficulty == 2;
    case -9950:
        return g_EgfDifficulty == 3;
    case -9949:
        return g_EgfEnemyManager->field10;
    case -9948:
        return g_EgfEnemyManager->field14;
    case -9947:
        return g_EgfEnemyManager->field18;
    case -9946:
        return g_EgfEnemyManager->fieldC0;
    case -9945:
        return g_EgfField4B4CF8 + 2 * g_EgfField4B4CF4;
    case -9944:
        return (int)pos.DistanceTo(&g_EgfPlayer->pos);
    case -9931:
        return g_EgfEnemyManager->fieldC8;
    case -9930:
        return g_EnemyVarGauge.GetRank();
    case -9927:
        if (g_EgfGameplayState->replay != 0 || g_EgfField4D33CC == 0)
            break;
        // fall through
    case -9957:
        return 1;
    case -9943:
        if (g_EgfEnemyManager->boss)
            return g_EgfEnemyManager->boss->intRegs[0];
        break;
    case -9942:
        if (g_EgfEnemyManager->boss)
            return g_EgfEnemyManager->boss->intRegs[1];
        break;
    case -9941:
        if (g_EgfEnemyManager->boss)
            return g_EgfEnemyManager->boss->intRegs[2];
        break;
    case -9940:
        if (g_EgfEnemyManager->boss)
            return g_EgfEnemyManager->boss->intRegs[3];
        break;
    case -9939:
        if (g_EgfEnemyManager->boss)
            return (int)g_EgfEnemyManager->boss->floatRegs[0];
        break;
    case -9938:
        if (g_EgfEnemyManager->boss)
            return (int)g_EgfEnemyManager->boss->floatRegs[1];
        break;
    case -9937:
        if (g_EgfEnemyManager->boss)
            return (int)g_EgfEnemyManager->boss->floatRegs[2];
        break;
    case -9936:
        if (g_EgfEnemyManager->boss)
            return (int)g_EgfEnemyManager->boss->floatRegs[3];
        break;
    case -9911: {
        const EgfEnemy *boss = g_EgfEnemyManager->boss;
        if (boss)
            return (int)atan2f(boss->vel.y, boss->vel.x);
        break;
    }
    case -9910:
        if (g_EgfEnemyManager->boss)
            return (int)g_EgfEnemyManager->boss->angle1;
        break;
    case -9909:
        return field11C4;
    case -9985:
        return intRegs[0];
    case -9984:
        return intRegs[1];
    case -9983:
        return intRegs[2];
    case -9982:
        return intRegs[3];
    case -9981:
        return (int)floatRegs[0];
    case -9980:
        return (int)floatRegs[1];
    case -9979:
        return (int)floatRegs[2];
    case -9978:
        return (int)floatRegs[3];
    case -9935:
        return (int)floatRegs[4];
    case -9934:
        return (int)floatRegs[5];
    case -9933:
        return (int)floatRegs[6];
    case -9932:
        return (int)floatRegs[7];
    case -9926:
        return g_EgfEnemyManager->intVars[0];
    case -9925:
        return g_EgfEnemyManager->intVars[1];
    case -9924:
        return g_EgfEnemyManager->intVars[2];
    case -9923:
        return g_EgfEnemyManager->intVars[3];
    case -9922:
        return (int)g_EgfEnemyManager->floatVars[0];
    case -9921:
        return (int)g_EgfEnemyManager->floatVars[1];
    case -9920:
        return (int)g_EgfEnemyManager->floatVars[2];
    case -9919:
        return (int)g_EgfEnemyManager->floatVars[3];
    case -9918:
        return (int)g_EgfEnemyManager->floatVars[4];
    case -9917:
        return (int)g_EgfEnemyManager->floatVars[5];
    case -9916:
        return (int)g_EgfEnemyManager->floatVars[6];
    case -9915:
        return (int)g_EgfEnemyManager->floatVars[7];
    case -9914:
        return field11C0;
    default:
        break;
    }
    return 0;
}

} // namespace th128
