#include "ParticleManager.h"

#include "Constants.h"

#include <SDL3/SDL_video.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_render.h>

void ParticleManager::Simulate(void* appState)
{
    //Get the current time so we can calculate the particle's next position
    Uint64 now = SDL_GetTicks();
    float dt = (now - prevTime) / 1000.0f;
    prevTime = now;

    //Change the Particle's y position
    const float FallRate = 10.f * Gravity * dt;

    std::shared_ptr<Particle> SandParticle = Particles[0];
    constexpr SDL_FColor ParticleColor{ 0,255,255,255 };

    SandParticle->y += FallRate;

    SandParticle->x = SDL_clamp(SandParticle->x, 0.0f, (float)(GridWidth - 1));
    SandParticle->y = SDL_clamp(SandParticle->y, 0.0f, (float)(GridHeight - 1));

    //Draw the particle
        //Particle color
    SDL_SetRenderDrawColor(currRenderer, ParticleColor.r, ParticleColor.g, ParticleColor.b, ParticleColor.a);

    ////Particles to draw
    //SDL_FPoint points[2] = { {SandParticle->GetPosition().x, SandParticle->GetPosition().y }, {100.0f, 100.0f}};

    //Render them 
    SDL_RenderPoint(currRenderer, SandParticle->x, SandParticle->y);
}

void ParticleManager::Initialize(SDL_Window* window, SDL_Renderer* renderer)
{
    if (useWindowSizeForGrid)
    {
        SDL_GetWindowSizeInPixels(window, &GridWidth, &GridHeight);
    }
    currRenderer = renderer;
    currWindow = window;


    //Debug
    SDL_FPoint origin{ 100.f, 100.f };
    std::shared_ptr<Particle> particle = std::make_shared<Particle>(origin);
    Particles.push_back(particle);
}

void ParticleManager::Clear()
{
    /*for (std::unique_ptr<Particle>& particle : Particles)
    {
        particle->Delete();
    }*/
}

//does not "adjust" to window size changing