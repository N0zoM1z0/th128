#include "../src/AnmWave3.hpp"
#include "../src/EnemyExtension.hpp"
namespace th128 {
struct BulletEdgeHeading {
    float x, y;
    void SetPolar(float angle, float radius);
};
}
th128::Aw3Vertex g_PolarVertex;
th128::BulletEdgeHeading g_PolarHeading;
th128::EnemyShooterPosition g_PolarShooter;
extern "C" void __stdcall PolarSettersProbe(float angle, float radius)
{
    g_PolarVertex.SetPolar(angle, radius);
    g_PolarHeading.SetPolar(angle, radius);
    g_PolarShooter.SetPolar(angle, radius);
}
