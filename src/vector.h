#ifndef __SimpleRayTracer__vector__
#define __SimpleRayTracer__vector__

#include <iostream>

class Vector
{
public:
    float X;
    float Y;
    float Z;
    
    Vector( float x, float y, float z);
    Vector();
    
    float dot(const Vector& v) const;
    Vector cross(const Vector& v) const;
    Vector operator+(const Vector& v) const;
    Vector operator-(const Vector& v) const;
    Vector& operator+=(const Vector& v);
    Vector operator*(float c) const;
    Vector operator-() const;
    Vector& normalize();
    float length() const;
    float lengthSquared() const;
    Vector reflection( const Vector& normal) const;
    bool triangleIntersection(const Vector& d, const Vector& a, const Vector& b,
                              const Vector& c, float& s) const;
    template<typename T>
    static T clamp(const T& value, const T& lower, const T& upper) {
        if (value < lower) return lower;
        if (value > upper) return upper;
        return value;
    }
   
 };

#endif /* defined(__SimpleRayTracer__vector__) */
