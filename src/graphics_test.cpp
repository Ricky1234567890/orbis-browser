#include "graphics.h"
#include <cstdio>
#include <cstdlib>

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    Scene2D scene(1920, 1080, 4);
    if (!scene.Init(0xC000000, 2)) {
        for (;;) sceKernelUsleep(1000000);
    }
    scene.FrameBufferFill(Color{18, 28, 42});
    scene.DrawRectangle(120, 120, 1680, 840, Color{35, 105, 150});
    scene.DrawRectangle(180, 180, 1560, 720, Color{20, 35, 52});
    scene.DrawRectangle(260, 280, 520, 24, Color{80, 190, 245});
    scene.DrawRectangle(260, 340, 980, 12, Color{220, 230, 240});
    int frame = 0;
    for (;;) {
        scene.SubmitFlip(frame);
        scene.FrameWait(frame);
        scene.FrameBufferSwap();
        ++frame;
    }
}
