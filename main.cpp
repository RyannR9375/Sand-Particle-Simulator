/* clear.c ... */

/*
 * This example code creates an SDL window and renderer, and then clears the
 * window to a different color every frame, so you'll effectively get a window
 * that's smoothly fading between colors.
 *
 * This code is public domain. Feel free to use it for any purpose!
 */

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "Particle.h"
#include "ParticleManager.h"

 /* We will use this renderer to draw into this window every frame. */
static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
    SDL_SetAppMetadata("Example Renderer Clear", "1.0", "com.example.renderer-clear");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("examples/renderer/clear", 640, 480, SDL_WINDOW_RESIZABLE, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    
    //Particle Mgr
    ParticleManager& ParticleMgr = ParticleManager::Instance(window, renderer);
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

static constexpr SDL_FColor BackgroundColor{ 0, 0, 0, 255 };
static constexpr SDL_FColor ParticleColor{ 0,255,255,255 };
static constexpr SDL_FPoint StartingPos{ 320.0f, 240.f };


/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void* appstate)
{
    //Set the draw color for the background
    SDL_SetRenderDrawColor(renderer, BackgroundColor.r, BackgroundColor.g, BackgroundColor.b, BackgroundColor.a);

    /* clear the window to the draw color. */
    SDL_RenderClear(renderer);

    ParticleManager& ParticleMgr = ParticleManager::Instance(window, renderer);
    ParticleMgr.Simulate(appstate);


    ////Get the current time so we can calculate the particle's next position
    //Uint64 now = SDL_GetTicks();
    //float dt = (now - prevTime) / 1000.0f;
    //prevTime = now;

    ////Change the Particle's y position
    //const float FallRate = 10.f * Gravity * dt;
    //SandParticle->y += FallRate;

    //int win_w, win_h;
    //SDL_GetWindowSizeInPixels(window, &win_w, &win_h);
    //SandParticle->x = SDL_clamp(SandParticle->x, 0.0f, (float)(win_w - 1));
    //SandParticle->y = SDL_clamp(SandParticle->y, 0.0f, (float)(win_h - 1));

    ////Draw the particle
    //    //Particle color
    //SDL_SetRenderDrawColor(renderer, ParticleColor.r, ParticleColor.g, ParticleColor.b, ParticleColor.a);
    //
    ////Particles to draw
    ////SDL_FPoint points[2] = { {SandParticle.GetPosition().x, SandParticle.GetPosition().y }, {100.0f, 100.0f}};
    //
    ////Render them 
    //SDL_RenderPoint(renderer, SandParticle->x, SandParticle->y);
    //SDL_RenderPoints(renderer, SandParticle, 1);

    /* put the newly-cleared rendering on the screen. */
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
    //delete SandParticle;
}
