//
//  LineBoxModel.cpp
//  CGXcode
//
//  Created by Philipp Lensing on 10.10.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "LineBoxModel.h"

LineBoxModel::LineBoxModel(float Width, float Height, float Depth)
{

    float halfWidth = Width * 0.5f;
    float halfDepth = Depth * 0.5f;
    float halfHeight = Depth * 0.5f;

    VB.begin();

    // Define coordinates for the box corners directly
    float xCoords[2] = {-halfWidth,halfWidth};
    float yCoords[2] = {-halfHeight,halfHeight};
    float zCoords[2] = {-halfDepth,halfDepth};
    //Vector xCoord(-halfWidth, halfWidth, 0);

    // Add horizontal lines on top and bottom planes
    for (int y = 0; y < 2; ++y) { // For bottom and top planes
        for (int x = 0; x < 2; ++x) {
            VB.addVertex(xCoords[x], yCoords[y], zCoords[0]);
            VB.addVertex(xCoords[x], yCoords[y], zCoords[1]);
        }
        for (int z = 0; z < 2; ++z) {
            VB.addVertex(xCoords[0], yCoords[y], zCoords[z]);
            VB.addVertex(xCoords[1], yCoords[y], zCoords[z]);
        }
    }

    // Add vertical lines connecting the top and bottom planes
    for (int x = 0; x < 2; ++x) {
        for (int z = 0; z < 2; ++z) {
            VB.addVertex(xCoords[x], yCoords[0], zCoords[z]); // Bottom point
            VB.addVertex(xCoords[x], yCoords[1], zCoords[z]); // Top point
        }
    }

    VB.end();
}



void LineBoxModel::draw(const BaseCamera& Cam)
{  
    BaseModel::draw(Cam);

    VB.activate();

    glDrawArrays(GL_LINES, 0, VB.vertexCount());

    VB.deactivate();
}
