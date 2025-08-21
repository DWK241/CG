#include "color.h"
#include <assert.h>

Color::Color() : R(0),G(0),B(0)
{
}

Color::Color( float r, float g, float b)
	:R(r),G(g),B(b)
{
}

Color Color:: operator*(const Color& c) const 
{
	Color color;
	color.R = this->R * c.R;
	color.G = this->G * c.G;
	color.B = this->B * c.B;
	return color;
}

Color Color::operator*(const float Factor) const
{
	Color color;
	color.R = this->R * Factor;
	color.G = this->G * Factor;
	color.B = this->B * Factor;
	return color;
}

Color Color::operator+(const Color& c) const
{
	Color color;
	color.R = this->R + c.R;
	color.G = this->G + c.G;
	color.B = this->B + c.B;
	return color;
}

Color& Color::operator+=(const Color& c)
{
	this->R += c.R;
	this->G += c.G;
	this->B += c.B;
	return *this;
}

Color Color::S(const Color& U,const Color& V) const {
	Color color;
	color.R = sqrt((U.R * U.R) + (V.R * V.R));
	color.G = sqrt((U.G * U.G) + (V.G * V.G));
	color.B = sqrt((U.B * U.B) + (V.B * V.B));
	return color;
}