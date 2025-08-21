//
//  Tank.cpp
//  CGXcode
//
//  Created by Philipp Lensing on 16.11.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "Tank.h"
#define _USE_MATH_DEFINES
#include "math.h"
#include "hilfsklasse.h"

Tank::Tank() : tmp(0,0,0), Winkel(0.0f)
{}

Tank::~Tank()
{
    delete Wanne;
    delete Turm;
}

bool Tank::loadModels(const char* ChassisFile, const char* CannonFile)
{
    if(ChassisFile != nullptr && CannonFile != nullptr){
        Wanne->load(ChassisFile, false);
        Wanne->shader(pShader, false);

        Turm->load(CannonFile, false);
        Turm->shader(pShader, false);




        return true;
    
    }

    return false;
}

void Tank::steer(float ForwardBackward, float LeftRight)
{
    ForwardBackward = std::max(-1.0f, std::min(1.0f, ForwardBackward));
    LeftRight = std::max(-1.0f, std::min(1.0f, LeftRight));

    if (ForwardBackward == Beschleunigung && LeftRight == Winkel)
        return;

    float smoothing = 0.2f;
    Beschleunigung = Beschleunigung + (ForwardBackward - Beschleunigung) * smoothing;
    Winkel = Winkel + (LeftRight - Winkel) * smoothing;
}

void Tank::aim(const Vector& Target )
{

   this->Ziel = Target;

}

void Tank::update(float dtime)
{

    mWanne = Wanne->transform();
    mBewegung.translation(Beschleunigung * dtime, 0, 0);
    mAusrichtung.rotationY(Winkel * dtime);

    mTransform = Wanne->transform() * mBewegung * mAusrichtung;
    Wanne->transform(mTransform);

    Vector turmPos = mTransform.translation();  // Position des Turms
    Vector zielVec = Ziel - turmPos;

    // 1. Berechne horizontale Richtung (Yaw)
    Vector horizontalVec = zielVec;
    horizontalVec.Y = 0;

    if (horizontalVec.lengthSquared() > 1e-6) {
        horizontalVec.normalize();

        // 2. Berechne gewünschten Pitch
        float distXZ = sqrt(zielVec.X * zielVec.X + zielVec.Z * zielVec.Z);
        float pitch = atan2(zielVec.Y, distXZ);

        // 3. Begrenze Pitch
        float minPitch = -M_PI / 30.0f;  // -30°
        float maxPitch = M_PI / 30.0f;  // +10°
        pitch = hilfsklasse::clamp(pitch, minPitch, maxPitch);

        // 4. Erzeuge neue Zielrichtung mit begrenztem Pitch
        Vector direction;
        direction.X = cos(pitch) * horizontalVec.X;
        direction.Y = sin(pitch);
        direction.Z = cos(pitch) * horizontalVec.Z;
        direction.normalize();

        // 5. Berechne neues Ziel mit begrenztem Pitch
        Vector limitedZiel = turmPos + direction;

        // 6. lookAt mit begrenztem Pitch
        mTurm.lookAt(limitedZiel, mTransform.up(), turmPos);
    }

    // 7. Rotation wie gehabt
    mRotation.rotationY(M_PI / 2);
    mTurm.invert();
    Turm->transform(mTurm * mRotation);


    /*
    mWanne = Wanne->transform();
    mBewegung.translation(Beschleunigung * dtime, 0, 0);
    mAusrichtung.rotationY(Winkel * dtime);
    
    mTransform = Wanne->transform() * mBewegung * mAusrichtung;
    Wanne->transform(mTransform);

    mTurm.lookAt(Ziel, mTransform.up(), mTransform.translation());
    mRotation.rotationY(M_PI / 2);
    mTurm.invert();
    Turm->transform(mTurm * mRotation);
    */



}


void Tank::draw(const BaseCamera& Cam)
{

    Turm->draw(Cam);
    Wanne->draw(Cam);

}

void Tank::setPosition(const Vector& pos)
{
	Position = pos;
    mTransform.identity();
    mTransform.translation(pos.X, pos.Y, pos.Z);
    Wanne->transform(mTransform);
    Turm->transform(mTransform);
}
