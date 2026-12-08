#pragma once
#include <SDL3/SDL_rect.h>

class Particle : public SDL_FPoint, 
				 public SDL_FColor
{
public:
	Particle() = default;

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
};