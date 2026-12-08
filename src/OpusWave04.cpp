#include "OpusWave04.hpp"

namespace th128 {

int Ow4ReplayManager::PlaybackFrame() {
    if (g_Ow4GameplayState == 0) {
        return 1;
    }
    if (tracks[stage].frame < 0) {
        g_Ow4Input.buttons = 0;
        g_Ow4Input.analogX = 0;
        g_Ow4Input.analogY = 0;
        return 1;
    }
    if (stage >= 0) {
        g_Ow4Input.prevButtons = g_Ow4Input.buttons;
        if (tracks[stage].frame < tracks[stage].header->frameCount) {
            unsigned short *input = tracks[stage].inputs;
            if (input[0] == 0xFFFF && input[1] == 0xFFFF && input[2] == 0xFFFF) {
                g_Ow4Input.buttons = 0;
                g_Ow4Input.analogX = 0;
                g_Ow4Input.analogY = 0;
                Ow4EndReplayPlayback();
                return 1;
            }
            g_Ow4Input.buttons = input[0];
            g_Ow4Input.analogX = tracks[stage].inputs[1];
            g_Ow4Input.analogY = tracks[stage].inputs[2];
            g_Ow4Input.UpdateRepeatMasks();
            slowRate = *tracks[stage].slowRates;
            tracks[stage].inputs += 3;
            if (frameCounter % 30 == 0) {
                tracks[stage].slowRates++;
            }
        } else {
            g_Ow4Input.buttons = 0;
            g_Ow4Input.analogX = 0;
            g_Ow4Input.analogY = 0;
        }
        tracks[stage].frame++;
    } else {
        g_Ow4Input.buttons = 0;
        g_Ow4Input.analogX = 0;
        g_Ow4Input.analogY = 0;
    }
    frameCounter++;
    return 1;
}

// 0x00442020: chain calculation callback registered for replay playback.
int Ow4ReplayManager::OnTick()
{
    return PlaybackFrame();
}

} // namespace th128
