#include <cstdio>
#include <sstream>
#include "graphics.h"
#include "controller.h"

static const int WIDTH = 1920;
static const int HEIGHT = 1080;
static int frameId = 0;
std::stringstream debugLogStream;

enum class Page { Home, Bookmarks, History };
static Page page = Page::Home;
static int focus = 0;

static Color rgb(unsigned char r, unsigned char g, unsigned char b) { return Color{r,g,b}; }

static void rect(Scene2D* s, int x, int y, int w, int h, Color c) {
    s->DrawRectangle(x, y, w, h, c);
}

static void drawMark(Scene2D* s, int x, int y, int scale) {
    const Color blue = rgb(70,190,255);
    rect(s,x,y,5*scale,scale,blue);
    rect(s,x,y,scale,7*scale,blue);
    rect(s,x,y+6*scale,5*scale,scale,blue);
    rect(s,x+4*scale,y+2*scale,scale,5*scale,blue);
}

static void render(Scene2D* s) {
    s->FrameBufferFill(rgb(12,15,21));
    rect(s,0,0,WIDTH,116,rgb(19,24,33));
    drawMark(s,48,35,6);

    // Address field and action controls
    rect(s,150,30,1180,56,rgb(31,38,50));
    rect(s,180,54,540,7,rgb(105,119,140));
    rect(s,1380,30,190,56,rgb(34,43,57));
    rect(s,1600,30,250,56,rgb(34,43,57));

    // Navigation rail
    rect(s,0,116,360,964,rgb(17,21,29));
    const int y[] = {205,315,425};
    for (int i=0;i<3;i++) {
        bool active = (i==focus);
        rect(s,35,y[i],290,76, active?rgb(35,62,83):rgb(23,29,38));
        rect(s,68,y[i]+34,active?175:125,8,
             active?rgb(110,205,245):rgb(105,119,140));
    }

    // Main content area
    rect(s,420,170,1420,245,rgb(20,26,35));
    drawMark(s,485,235,12);
    rect(s,650,250,540,12,rgb(220,229,238));
    rect(s,650,285,760,8,rgb(104,119,137));

    rect(s,420,455,1420,94,rgb(28,35,46));
    rect(s,475,496,620,8,rgb(105,120,138));

    // Quick access tiles
    for(int i=0;i<4;i++) {
        int x=420+i*360;
        rect(s,x,600,320,220,rgb(24,31,42));
        rect(s,x+32,650,90,9,rgb(85,105,125));
        rect(s,x+32,685,205,7,rgb(57,73,91));
        rect(s,x+32,720,150,7,rgb(57,73,91));
    }

    // Footer status strip
    rect(s,0,1040,WIDTH,40,rgb(19,24,33));
    rect(s,40,1057,180,6,rgb(75,91,108));
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);

    Scene2D* scene = new Scene2D(WIDTH, HEIGHT, 4);
    if (!scene->Init(0xC000000, 2)) {
        std::printf("ORBIS BROWSER: video initialization failed\n");
        for (;;) {}
    }

    Controller* pad = new Controller();
    const bool padReady = pad->Init(-1);
    std::printf("ORBIS BROWSER native UI started; controller=%s\n",
                padReady ? "ready" : "unavailable");

    for (;;) {
        if (padReady) {
            pad->Poll();
            if (pad->DpadUpPressed()) focus = (focus + 2) % 3;
            if (pad->DpadDownPressed()) focus = (focus + 1) % 3;
            if (pad->XPressed()) {
                page = focus==1 ? Page::Bookmarks :
                       focus==2 ? Page::History : Page::Home;
            }
            if (pad->CirclePressed()) {
                page = Page::Home;
                focus = 0;
            }
            if (pad->StartPressed()) {
                page = Page::Home;
                focus = 0;
            }
        }

        render(scene);
        scene->SubmitFlip(frameId);
        scene->FrameWait(frameId);
        scene->FrameBufferSwap();
        ++frameId;
    }
    return 0;
}
