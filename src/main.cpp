#include "linalg/linalg.hpp"
#include "camera.hpp"
#include <cmath>
#include <print>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static f64 then = 0;
static f64 delta_time = 0;

// scene objects
static Camera camera = Camera(
    Vec3(0, 0, 3),
    Vec3(0, 0, -1),
    Vec3(1, 0, 0),
    90.f,
    4.f,
    640, 480
);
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
const Vec3 axis = Vec3(0, 0, -10);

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
    const f64 now = ((double) SDL_GetTicks()) / 1000.0;
    delta_time = now - then;
    then = now;

    SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColorFloat(renderer, 0, 1, 0, SDL_ALPHA_OPAQUE_FLOAT);
    // render the cube
    Vec3 screen_points[8];
    for (u8 i = 0; i < 8; i++) {
        screen_points[i] = camera.world2screen(cube_vertex_positions[i]);
    }

    for (u8 i = 0; i < 7; i++) {
        Vec3 point = screen_points[i];
        Vec3 point2 = screen_points[i + 1];
        SDL_RenderLine(renderer, point.x, point.y, point2.x, point2.y);
    }
    SDL_RenderLine(renderer, screen_points[1].x, screen_points[1].y, screen_points[6].x, screen_points[6].y);
    SDL_RenderLine(renderer, screen_points[2].x, screen_points[2].y, screen_points[5].x, screen_points[5].y);
    SDL_RenderLine(renderer, screen_points[0].x, screen_points[0].y, screen_points[3].x, screen_points[3].y);
    SDL_RenderLine(renderer, screen_points[4].x, screen_points[4].y, screen_points[7].x, screen_points[7].y);
    SDL_RenderLine(renderer, screen_points[0].x, screen_points[0].y, screen_points[7].x, screen_points[7].y);

    // centre of cube
    Vec3 centre{};
    for (Vec3 vpos : cube_vertex_positions)
        centre = centre + vpos;
    centre = (1 / 8.f) * centre;

    // update positions
    Mat4 rot = Mat4::translate(centre);
    rot = Mat4::rotate(Vec3(0, 1), M_PI / 12 * delta_time) * rot;
    rot = Mat4::rotate(Vec3(1, 0), M_PI / 10 * delta_time) * rot;
    rot = Mat4::rotate(Vec3(0, 0, 1), M_PI / 15 * delta_time) * rot;
    rot = Mat4::translate(-1 * centre) * rot;
    rot = Mat4::translate(axis) * rot;
    rot = Mat4::rotate(Vec3(-1, 1, -0.5).normalized(), M_PI / 10 * delta_time) * rot;
    rot = Mat4::translate(-1 * axis) * rot;
    for (u8 i = 0; i < 8; i++) {
        cube_vertex_positions[i] = rot * cube_vertex_positions[i];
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
