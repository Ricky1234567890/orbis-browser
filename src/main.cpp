#include <SDL.h>
#include <cstdio>

enum class Page { Home, Bookmarks, History };
static Page currentPage = Page::Home;
static int selected = 0;
static bool running = true;

static void drawRect(SDL_Renderer* r, int x, int y, int w, int h,
                     Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255) {
    SDL_SetRenderDrawColor(r, red, green, blue, alpha);
    SDL_Rect rect{x, y, w, h};
    SDL_RenderFillRect(r, &rect);
}

// Small geometric glyphs keep this first prototype independent of external font files.
static void drawMark(SDL_Renderer* r, int x, int y, int scale) {
    SDL_SetRenderDrawColor(r, 70, 190, 255, 255);
    SDL_Rect a{x, y, 5 * scale, scale};
    SDL_Rect b{x, y, scale, 7 * scale};
    SDL_Rect c{x, y + 6 * scale, 5 * scale, scale};
    SDL_RenderFillRect(r, &a);
    SDL_RenderFillRect(r, &b);
    SDL_RenderFillRect(r, &c);
    SDL_Rect d{x + 4 * scale, y + 2 * scale, scale, 5 * scale};
    SDL_RenderFillRect(r, &d);
}

static void render(SDL_Renderer* r) {
    SDL_SetRenderDrawColor(r, 12, 15, 21, 255);
    SDL_RenderClear(r);

    drawRect(r, 0, 0, 1280, 78, 19, 24, 33);
    drawMark(r, 34, 24, 4);
    drawRect(r, 95, 18, 850, 42, 31, 38, 50);
    drawRect(r, 112, 31, 500, 5, 105, 119, 140);
    drawRect(r, 970, 18, 120, 42, 34, 43, 57);
    drawRect(r, 1105, 18, 140, 42, 34, 43, 57);

    drawRect(r, 0, 78, 250, 642, 17, 21, 29);
    const int navY[] = {130, 205, 280};
    for (int i = 0; i < 3; ++i) {
        const bool active = (i == selected);
        drawRect(r, 24, navY[i], 202, 54,
                 active ? 35 : 23, active ? 62 : 29, active ? 83 : 38);
        drawRect(r, 44, navY[i] + 20, 110, 5,
                 active ? 110 : 105, active ? 205 : 119, active ? 245 : 140);
    }

    drawRect(r, 280, 110, 950, 155, 20, 26, 35);
    drawMark(r, 320, 150, 8);
    drawRect(r, 390, 158, 390, 8, 220, 229, 238);
    drawRect(r, 390, 184, 510, 5, 104, 119, 137);

    drawRect(r, 315, 300, 850, 62, 28, 35, 46);
    drawRect(r, 345, 327, 390, 6, 105, 120, 138);

    for (int i = 0; i < 4; ++i) {
        drawRect(r, 315 + i * 218, 405, 190, 112, 24, 31, 42);
        drawRect(r, 335 + i * 218, 430, 80, 6, 85, 105, 125);
        drawRect(r, 335 + i * 218, 452, 125, 5, 57, 73, 91);
    }

    drawRect(r, 0, 690, 1280, 30, 19, 24, 33);
    SDL_RenderPresent(r);
}

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "ORBIS BROWSER", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1280, 720, SDL_WINDOW_SHOWN
    );
    if (!window) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_GameController* controller = nullptr;
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (SDL_IsGameController(i)) {
            controller = SDL_GameControllerOpen(i);
            if (controller) break;
        }
    }

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE: currentPage = Page::Home; selected = 0; break;
                    case SDLK_UP: selected = (selected + 2) % 3; break;
                    case SDLK_DOWN: selected = (selected + 1) % 3; break;
                    case SDLK_RETURN:
                    case SDLK_SPACE:
                        currentPage = selected == 1 ? Page::Bookmarks :
                                      selected == 2 ? Page::History : Page::Home;
                        break;
                    default: break;
                }
            }
            if (event.type == SDL_CONTROLLERBUTTONDOWN) {
                switch (event.cbutton.button) {
                    case SDL_CONTROLLER_BUTTON_DPAD_UP: selected = (selected + 2) % 3; break;
                    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: selected = (selected + 1) % 3; break;
                    case SDL_CONTROLLER_BUTTON_B: currentPage = Page::Home; selected = 0; break;
                    case SDL_CONTROLLER_BUTTON_A:
                        currentPage = selected == 1 ? Page::Bookmarks :
                                      selected == 2 ? Page::History : Page::Home;
                        break;
                    default: break;
                }
            }
        }
        render(renderer);
        SDL_Delay(16);
    }

    if (controller) SDL_GameControllerClose(controller);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
