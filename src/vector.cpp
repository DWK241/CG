#include "vector.h"
#include <assert.h>
#include <math.h>
#include <sstream> 
#define EPSILON 1e-6

Vector::Vector( float x, float y, float z)
{
	this->X = x;
	this->Y = y;
	this->Z = z;
}

Vector::Vector()
{
	this->X = 0.0;
	this->Y = 0.0;
	this->Z = 0.0;
}

float Vector::dot(const Vector& v) const
{
	return v.X * this->X +
		   v.Y * this->Y + 
		   v.Z * this->Z;
}

Vector Vector::cross(const Vector& v) const  
{
	Vector u;
	u.X = this->Y * v.Z - this->Z * v.Y;
	u.Y = this->Z * v.X - this->X * v.Z;
	u.Z = this->X * v.Y - this->Y * v.X;
	return u;
}



Vector Vector::operator+(const Vector& v) const
{ 
	Vector u;
	u.X = this->X + v.X;
	u.Y = this->Y + v.Y;
	u.Z = this->Z + v.Z;
	return u; 
}

Vector Vector::operator-(const Vector& v) const
{
	Vector u;
	u.X = this->X - v.X;
	u.Y = this->Y - v.Y;
	u.Z = this->Z - v.Z;
	return u;
}

Vector Vector::operator*(float c) const
{
	Vector u;
	u.X = this->X * c;
	u.Y = this->Y * c;
	u.Z = this->Z * c;
	return u;
}

Vector Vector::operator-() const
{
	return *this * -1;
}

Vector& Vector::operator+=(const Vector& v)
{
	*this = *this + v;
	return *this;
}

Vector& Vector::normalize()
{
	float len = length();
	*this = *this * (1 / len); 
	return *this;
} 

float Vector::length() const
{
	return sqrt(lengthSquared());
}

float Vector::lengthSquared() const
{
	return (this->X * this->X) + (this->Y * this->Y) + (this->Z * this->Z);
}

Vector Vector::reflection( const Vector& normal) const
{
	Vector reflected_vector;
	reflected_vector = *this - normal * (this->dot(normal)) * 2;
	return reflected_vector; 
}

bool Vector::triangleIntersection(const Vector& d, const Vector& a, const Vector& b, const Vector& c, float& s) const
{
	//Define the Triangle on the plane
	Vector AB = b - a;
	Vector AC = c - a;

	//calculate the normal vector using the Cross product, and then normalize it
	Vector normal = AB.cross(AC).normalize();

	//Schritt 1: Schnittpunkt mit der Ebene bestimmen in der das Dreieck liegt
	// we just need a reference to the triangle so we could use a,b or c
	s = (b - *this).dot(normal) / d.dot(normal);

	//Hint for me: The intersection must happen infront of the triangle so s must be positive. We also need the smallest s possible so we could use an Epsilon here
	if (s <= 0) { return false; }

	Vector p = *this + (d * s); //p=o+sd

	//Schritt 2: Prüfen ob Schnittpunkt mit Ebene innerhalb des Dreiecks liegt
	//Define the Three smaller triangles formed from the intersected point p

	float ABC = 0.5f * (AB.cross(AC)).length(); // Area of the main triangle ABC

	Vector AP = p - a;
	Vector BP = p - b;
	Vector CP = p - c;

	//The Areas of the three triangles
	float APB = 0.5f * (AP.cross(AB)).length();
	float BPC = 0.5f * (BP.cross(c - b)).length();
	float CPA = 0.5f * (CP.cross(a - c)).length();

	//When the three smaller triangles have a bigger area then the bullet missed

	return (ABC + EPSILON) >= (APB + BPC + CPA);
}

