#include "graphics.h"
#include <cstdio>
#include <cstdlib>

static const Color BG{13, 18, 29};
static const Color PANEL{24, 34, 50};
static const Color PANEL2{31, 44, 64};
static const Color EDGE{48, 68, 92};
static const Color CYAN{65, 190, 245};
static const Color WHITE{230, 238, 247};
static const Color MUTED{112, 135, 160};

static void drawButton(Scene2D& s, int x, int y, int w, int h, bool active=false) {
    s.DrawRectangle(x, y, w, h, active ? Color{30, 91, 126} : PANEL2);
    s.DrawRectangle(x, y, w, 3, active ? CYAN : EDGE);
}

static void drawBrowserHome(Scene2D& s) {
    s.FrameBufferFill(BG);

    // Header
    s.DrawRectangle(0, 0, 1920, 92, Color{17, 25, 39});
    s.DrawRectangle(0, 89, 1920, 3, EDGE);
    s.DrawRectangle(52, 28, 38, 38, CYAN);
    s.DrawRectangle(61, 37, 20, 20, BG);
    s.DrawRectangle(108, 38, 190, 14, WHITE);
    s.DrawRectangle(108, 60, 125, 6, MUTED);

    // Navigation and address bar
    drawButton(s, 52, 118, 58, 54);
    drawButton(s, 120, 118, 58, 54);
    drawButton(s, 188, 118, 58, 54);
    s.DrawRectangle(270, 118, 1325, 54, PANEL);
    s.DrawRectangle(292, 143, 14, 14, CYAN);
    s.DrawRectangle(324, 140, 720, 9, MUTED);
    drawButton(s, 1610, 118, 110, 54, true);
    drawButton(s, 1734, 118, 134, 54);

    // Bookmarks strip
    s.DrawRectangle(52, 194, 1816, 48, Color{18, 27, 41});
    for (int i=0; i<6; ++i) {
        int x=72+i*205;
        s.DrawRectangle(x, 208, 20, 20, i==0 ? CYAN : MUTED);
        s.DrawRectangle(x+32, 214, 120+(i%2)*35, 8, WHITE);
    }

    // Main welcome panel
    s.DrawRectangle(52, 274, 1816, 260, PANEL);
    s.DrawRectangle(52, 274, 8, 260, CYAN);
    s.DrawRectangle(104, 324, 440, 24, WHITE);
    s.DrawRectangle(104, 370, 690, 10, MUTED);
    s.DrawRectangle(104, 394, 560, 10, MUTED);
    drawButton(s, 104, 446, 210, 52, true);
    drawButton(s, 330, 446, 170, 52);

    // Quick access tiles
    s.DrawRectangle(52, 568, 1816, 3, EDGE);
    s.DrawRectangle(52, 602, 260, 16, WHITE);
    for (int i=0; i<5; ++i) {
        int x=52+i*366;
        s.DrawRectangle(x, 646, 340, 210, PANEL);
        s.DrawRectangle(x+22, 670, 52, 52, Color{38, 83, 112});
        s.DrawRectangle(x+92, 684, 180, 10, WHITE);
        s.DrawRectangle(x+92, 708, 125, 7, MUTED);
        s.DrawRectangle(x+22, 754, 290, 5, EDGE);
        s.DrawRectangle(x+22, 778, 230, 5, EDGE);
    }

    // Footer/status area
    s.DrawRectangle(0, 1018, 1920, 62, Color{17, 25, 39});
    s.DrawRectangle(52, 1044, 12, 12, Color{70, 205, 135});
    s.DrawRectangle(80, 1047, 300, 7, MUTED);
    s.DrawRectangle(1740, 1047, 128, 7, MUTED);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    Scene2D scene(1920, 1080, 4);
    if (!scene.Init(0xC000000, 2)) {
        for (;;) sceKernelUsleep(1000000);
    }
    int frame = 0;
    for (;;) {
        drawBrowserHome(scene);
        scene.SubmitFlip(frame);
        scene.FrameWait(frame);
        scene.FrameBufferSwap();
        ++frame;
    }
}
