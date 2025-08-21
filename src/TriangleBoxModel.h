//
//  TriangleBoxModel.hpp
//  CGXcode
//
//  Created by Philipp Lensing on 10.10.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#ifndef TriangleBoxModel_hpp
#define TriangleBoxModel_hpp

#include <stdio.h>

#include <stdio.h>
#include "basemodel.h"
#include "vertexbuffer.h"
#include "indexbuffer.h"

class TriangleBoxModel : public BaseModel
{
public:
    TriangleBoxModel(float Width = 1, float Height = 1, float Depth = 1);
    virtual ~TriangleBoxModel() {}
    virtual void draw(const BaseCamera& Cam);
   // virtual void side(const Vector& a, const Vector& b, const Vector& c, const Vector& d, const Vector& normale);
    virtual void side(const Vector& a, const Vector& b, const Vector& c, const Vector& d, const Vector& normale, float u0, float v0, float u1, float v1);

protected:
    VertexBuffer VB;
    IndexBuffer IB;
    float width;
    float height;
    float depth;
};


#endif /* TriangleBoxModel_hpp */
