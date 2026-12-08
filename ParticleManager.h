#pragma once

#include "Cell.h"

//Keep track of all current particles on the screen
//and determine whether or not it needs to "re-evaluate" it's position -> optimization
class ParticleManager final
{
public:
	static ParticleManager& Instance() noexcept
	{
		static ParticleManager instance;
		return instance;
	}

	ParticleManager(const ParticleManager&) = delete;
	ParticleManager& operator=(const ParticleManager&) = delete;

	ParticleManager(ParticleManager&&) = delete;
	ParticleManager& operator=(ParticleManager&&) = delete;

	void Simulate(void* appState);
	
	void SetMaxLoad(float newMaxLoad)
	{
		MaxLoad = newMaxLoad;
	}

	Cell& GetCell(int x, int y)
	{
		return Grid[y * GridWidth + x];
	}

	void Clear();

private:
	ParticleManager() = default;
	~ParticleManager() = default;
	
	int MaxLoad = 100.0f;

	std::vector<Cell> Grid;
	int GridWidth  = 0;
	int GridHeight = 0;
	
	bool useWindowSizeForGrid = true;

	Uint64 prevTime = 0.f;
};