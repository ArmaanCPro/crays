#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <math.h>

#define WIDTH 1200
#define HEIGHT 700
#define COLOR_WHITE 0xffffffff
#define COLOR_GRAY 0xdddddddd
#define COLOR_RAY 0x44d43b
#define COLOR_BLUR 0xbd6800
#define RAYS_NUMBER 1000
#define RAY_THICKNESS 1

typedef struct
{
    double x;
    double y;
    double r;
} Circle;

typedef struct
{
    double x_start;
    double y_start;
    double angle;
} Ray;

void FillCircle(SDL_Surface* surface, Circle circle, Uint32 color)
{
    double radius_squared = pow(circle.r, 2);
    for (double y = circle.y - circle.r; y < circle.y + circle.r; y++)
    {
        for (double x = circle.x - circle.r; x < circle.x + circle.r; x++)
        {
            double distance_squared = pow(x - circle.x, 2) + pow(y - circle.y, 2);
            if (distance_squared < radius_squared)
            {
                SDL_Rect pixel = (SDL_Rect) {x, y, 1, 1};
                SDL_FillRect(surface, &pixel, color);
            }
        }
    }
}

void FillRays(SDL_Surface* surface, Ray rays[RAYS_NUMBER], Uint32 color, [[maybe_unused]] Uint32 blur_color, Circle object)
{
    double radius_squared = pow(object.r, 2);
    for (int i = 0; i < RAYS_NUMBER; i++)
    {
        Ray ray = rays[i];

        double x_draw = ray.x_start;
        double y_draw = ray.y_start;
        bool end_of_screen = false;
        bool object_hit = false;
        double step = 1;
        while (!end_of_screen && !object_hit)
        {
            x_draw += step * cos(ray.angle);
            y_draw += step * sin(ray.angle);

            SDL_Rect ray_point = (SDL_Rect) { x_draw, y_draw, RAY_THICKNESS, RAY_THICKNESS };
            [[maybe_unused]] double blur_size = 3 * RAY_THICKNESS;
            [[maybe_unused]] SDL_Rect ray_blur = (SDL_Rect) { x_draw, y_draw, blur_size, blur_size };
            //SDL_FillRect(surface, &ray_blur, blur_color);
            SDL_FillRect(surface, &ray_point, color);

            if (x_draw < 0 || x_draw >= WIDTH)
            {
                end_of_screen = true;
            }
            if (y_draw < 0 || y_draw >= HEIGHT)
            {
                end_of_screen = true;
            }

            // does the ray hit the object?
            double distance_squared = pow(x_draw - object.x, 2) + pow(y_draw - object.y, 2);
            if (distance_squared < radius_squared)
            {
                break;
            }
        }
    }
}

void generate_rays(Circle circle, Ray rays[RAYS_NUMBER])
{
    double angle_delta = (2 * M_PI) / RAYS_NUMBER;
    for (int i = 0; i < RAYS_NUMBER; i++)
    {
        double angle = angle_delta * i;
        Ray ray = (Ray) { circle.x, circle.y, angle };
        rays[i] = ray;
    }
}

int main()
{
    SDL_SetHint(SDL_HINT_VIDEODRIVER, "wayland");
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Could not initialize SDL2");
    }

    SDL_Window* window = SDL_CreateWindow("crays", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0 );

    SDL_Surface* surface = SDL_GetWindowSurface(window);

    SDL_Rect erase_rect = (SDL_Rect) { 0, 0, WIDTH, HEIGHT };


    Circle circle = (Circle) { 200, 200, 50 };
    Circle shadow_circle = (Circle) { 650, 300, 140 };
    double shadow_circle_speed_y = 3;

    Ray rays[RAYS_NUMBER];
    generate_rays(circle, rays);

    bool simulation_running = true;
    SDL_Event event;
    while (simulation_running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                simulation_running = false;
            }
            if (event.type == SDL_MOUSEMOTION && event.motion.state != 0)
            {
                circle.x = event.motion.x;
                circle.y = event.motion.y;
                generate_rays(circle, rays);
            }
        }
        SDL_FillRect(surface, &erase_rect, 0x0);
        FillRays(surface, rays, COLOR_RAY, COLOR_BLUR, shadow_circle);

        FillCircle(surface, circle, COLOR_WHITE);
        FillCircle(surface, shadow_circle, COLOR_WHITE);

        // move shadow circle
        {
            shadow_circle.y += shadow_circle_speed_y;
            if (shadow_circle.y - shadow_circle.r < 0)
            {
                shadow_circle_speed_y = -shadow_circle_speed_y;
            }
            if (shadow_circle.y + shadow_circle.r > HEIGHT)
            {
                shadow_circle_speed_y = -shadow_circle_speed_y;
            }
        }

        SDL_UpdateWindowSurface(window);
        SDL_Delay(10);
    }


    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

