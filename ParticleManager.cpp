#include "ParticleManager.h"

#include <SDL3/SDL.h>
#include "Constants.h"

void ParticleManager::Simulate(void* appState)
{
    //Get the current time so we can calculate the particle's next position
    Uint64 now = SDL_GetTicks();
    float dt = (now - prevTime) / 1000.0f;
    prevTime = now;

    //Change the Particle's y position
    const float FallRate = 10.f * Gravity * dt;
    //SandParticle->y += FallRate;

    int win_w, win_h;
    //SDL_GetWindowSizeInPixels(window, &win_w, &win_h);
    //SandParticle->x = SDL_clamp(SandParticle->x, 0.0f, (float)(win_w - 1));
    //SandParticle->y = SDL_clamp(SandParticle->y, 0.0f, (float)(win_h - 1));

    //Draw the particle
        //Particle color
    //SDL_SetRenderDrawColor(renderer, ParticleColor.r, ParticleColor.g, ParticleColor.b, ParticleColor.a);

    //Particles to draw
    //SDL_FPoint points[2] = { {SandParticle.GetPosition().x, SandParticle.GetPosition().y }, {100.0f, 100.0f}};

    //Render them 
    //SDL_RenderPoint(renderer, SandParticle->x, SandParticle->y);
}

void ParticleManager::Clear()
{

}
