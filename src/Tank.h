//
//  Tank.hpp
//  CGXcode
//
//  Created by Philipp Lensing on 16.11.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#ifndef Tank_hpp
#define Tank_hpp

#include <stdio.h>
#include "model.h"

class Tank : public BaseModel
{
public:

    Model* Turm = new Model;
    Model* Wanne = new Model;

    Tank();
    virtual ~Tank();
    bool loadModels(const char* ChassisFile, const char* CannonFile);
    void steer( float ForwardBackward, float LeftRight);
    void aim( const Vector& Target );
    void update(float dtime);
    void setPosition(const Vector& pos);
    virtual void draw(const BaseCamera& Cam);

    Vector Tank::getPosition() { return mTransform.translation(); }
    Vector Tank::getForward() {Vector z = Vector(0, 0, 1);return mTransform.transformVec3x3(z); }
    Vector Tank::getTurmForward() {return mTurm.forward().normalize();}

protected:
    Vector tmp;
    Vector Ziel;

    Vector Position;

    float Beschleunigung;
    float Winkel;
    float Ausrichtung;

    Matrix mTransform;
    Matrix mBewegung;
    Matrix mAusrichtung;
    Matrix mRotation;
    Matrix mWanne;
    Matrix mTurm;

};

#endif /* Tank_hpp */
