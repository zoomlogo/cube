#include "linalg/linalg.hpp"
#include "camera.hpp"
#include <cmath>
#include <print>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

// scene objects
static Camera camera = Camera(640, 480);
static Vec3 cube_vertex_positions[8] = {
    Vec3(-1),
    Vec3(-1, -1, 1),
    Vec3(-1, 1, 1),
    Vec3(-1, 1, -1),
    Vec3(1, 1, -1),
    Vec3(1),
    Vec3(1, -1, 1),
    Vec3(1, -1, -1)
};

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("cube", 640, 480, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    camera.print();

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    const double now = ((double) SDL_GetTicks()) / 1000.0;
    SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColorFloat(renderer, 0, 1, 0, SDL_ALPHA_OPAQUE_FLOAT);
    for (auto point : cube_vertex_positions) {
        Vec3 xy = camera.world2screen(point);
        if (xy.z != -1) {
            SDL_RenderPoint(renderer, xy.x, xy.y);
        }
    }

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
}
