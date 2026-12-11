#pragma once

#include "Cell.h"
#include "Particle.h"
#include <memory>
#include <vector>

struct SDL_Window;
struct SDL_Renderer;

//Keep track of all current particles on the screen
//and determine whether or not it needs to "re-evaluate" it's position -> optimization
class ParticleManager final
{
public:
	static ParticleManager& Instance(SDL_Window* window, SDL_Renderer* renderer) noexcept
	{
		static ParticleManager instance(window, renderer);
		return instance;
	}

	ParticleManager(const ParticleManager&) = delete;
	ParticleManager& operator=(const ParticleManager&) = delete;

	ParticleManager(ParticleManager&&) = delete;
	ParticleManager& operator=(ParticleManager&&) = delete;

	void Simulate(void* appState);

	void Initialize(SDL_Window* window, SDL_Renderer* renderer);
	
	void SetMaxLoad(int newMaxLoad)
	{
		MaxLoad = newMaxLoad;
	}

	Cell& GetCell(int x, int y)
	{
		return Grid[y * GridWidth + x];
	}

	void UseWindowSizeForGrid(bool use)
	{
		useWindowSizeForGrid = use;
	}

	void Clear();

private:
	ParticleManager(SDL_Window* window, SDL_Renderer* renderer)
	{
		Initialize(window, renderer);
	}

	~ParticleManager() = default;
	
	int MaxLoad = 100;

	std::vector<Cell> Grid;
	int GridWidth  = 0;
	int GridHeight = 0;

	std::vector<std::shared_ptr<Particle>> Particles;
	
	bool useWindowSizeForGrid = true;

	Uint64 prevTime = 0.f;

	SDL_Window* currWindow;
	SDL_Renderer* currRenderer;
};