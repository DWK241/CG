//
//  Application.hpp
//  ogl4
//
//  Created by Philipp Lensing on 16.09.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#ifndef Application_hpp
#define Application_hpp

#include <stdio.h>
#include <list>
#include "camera.h"
#include "phongshader.h"
#include "constantshader.h"
#include "vertexbuffer.h"
#include "indexbuffer.h"
#include "basemodel.h"
#include "ShadowMapGenerator.h"
#include "Tank.h"
#include "Terrain.h"
class Application
{
public:
    typedef std::list<BaseModel*> ModelList;
    Application(GLFWwindow* pWin);
    void start();
    void update(float dtime);
    void draw();
    void end();    


protected:

	void createSkydome();
    void createTerrain();
    void createPlayer();
    void movement();
    void aim();
    void cam();
    Vector calc3DRay(float x, float y, Vector& Pos);

    Camera Cam;
    ModelList Models;
    GLFWwindow* pWindow;
	ShadowMapGenerator ShadowGenerator;

    Tank* pTank;
    Model* pSkybox;
    

    Terrain* pTerrain;
    float ox = 0, oy = 0;
    const float scale = 0.5;
    const float min = 10;
    const float max = 150;


};

#endif /* Application_hpp */
