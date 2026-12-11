#pragma once
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_pixels.h>

class Particle : public SDL_FPoint, 
				 public SDL_FColor
{
public:
	Particle()
	{
		x = 0;
		y = 0;
	}

	Particle(SDL_FPoint point)
	{
		SetPosition(point.x, point.y);
		SetColor(255,255,255,255);
	}

	Particle(SDL_FPoint point, SDL_FColor color)
	{
		SetPosition(point.x, point.y);
		SetColor(color.r, color.g, color.b, color.a);
	}

	~Particle() = default;

	const SDL_FPoint GetPosition() const { return { x,y }; }
	const SDL_FColor GetColor() const { return { r,g,b,a }; }
	
	void SetPosition(float newX, float newY)
	{
		x = newX;
		y = newY;
	}

	void SetColor(float newR, float newG, float newB, float newA)
	{
		r = newR;
		g = newG;
		b = newB;
		a = newA;
	}

	void Delete()
	{
		delete this;
	}
};