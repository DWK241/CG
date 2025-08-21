//
//  Application.cpp
//  ogl4
//
//  Created by Philipp Lensing on 16.09.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "Application.h"
#ifdef WIN32
#include <GL/glew.h>
#include <glfw/glfw3.h>
#define _USE_MATH_DEFINES
#include <math.h>
#else
#define GLFW_INCLUDE_GLCOREARB
#define GLFW_INCLUDE_GLEXT
#include <glfw/glfw3.h>
#endif
#include "lineplanemodel.h"
#include "triangleplanemodel.h"
#include "trianglespheremodel.h"
#include "lineboxmodel.h"
#include "triangleboxmodel.h"
#include "model.h"
#include "ShaderLightmapper.h"
#include "UnlitShader.h"
#include <fstream>
#include <sstream>
#include "TerrainShader.h"
#include "hilfsklasse.h"
using namespace std;

#ifdef WIN32
#define ASSET_DIRECTORY "../../assets/"
#else
#define ASSET_DIRECTORY "../assets/"
#endif


Application::Application(GLFWwindow* pWin) : pWindow(pWin), Cam(pWin)
{
}
void Application::start()
{



    glEnable(GL_DEPTH_TEST); // enable depth-testing
    glDepthFunc(GL_LESS); // depth-testing interprets a smaller value as "closer"
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	createSkydome();
	createTerrain();
	createPlayer();
    
    
}

void Application::update(float dtime)
{
    movement();
    aim();
	pTank->update(dtime);
    cam();
    Cam.update();
}

void Application::cam() {
/*
    Vector tankPos = pTank->getPosition();
    Vector forward = pTank->getForward();
    forward.normalize();

    float camHeight = 25.0f;

    Vector camPos = tankPos - forward;
    camPos.Y += camHeight;

    Cam.setPosition(camPos);
    Cam.setTarget(tankPos);
    */

    /*
    Vector tankPos = pTank->getPosition();
    Vector forward = pTank->getForward().normalize(); // Richtung, in die der Panzer zeigt

    float camHeight = 25.0f;

    // Kamera steht direkt über dem Panzer
    Vector camPos = tankPos + Vector(0, camHeight, 0);

    // Der Up-Vektor der Kamera soll *entgegengesetzt* zum Panzer-Forward sein
    Vector camUp = -forward;  // damit zeigt die Panzer-Spitze im Bild nach oben

    Cam.setPosition(camPos);
    Cam.setTarget(tankPos);
    Cam.setUp(camUp);*/
}

void Application::draw()
{
    // 1. clear screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 2. setup shaders and draw models
    for (ModelList::iterator it = Models.begin(); it != Models.end(); ++it)
    {
        (*it)->draw(Cam);
    }

    // 3. check once per frame for opengl errors
    GLenum Error = glGetError();
    assert(Error == 0);
}
void Application::end()
{
    for (ModelList::iterator it = Models.begin(); it != Models.end(); ++it)
        delete* it;

    Models.clear();
}

void Application::createSkydome()
{
	Matrix m, n;

	UnlitShader* pUnlit = new UnlitShader();

	//unlit shader fÃ¼r die SkyBox, skybox.mtl durchgehen bis zum map_Kd Eintrag. Wenn gefunden den Dateinamen auslesen
	/*std::string textureFile;
	{
		std::ifstream in(ASSET_DIRECTORY "Skydome.mtl");
		std::string line;
		while (std::getline(in, line)) {
			if (line.rfind("map_Kd ", 0) == 0) {
				std::istringstream iss(line);
				std::string tag;
				iss >> tag >> textureFile;
				break;
			}
		}
	}*/



	Texture* skyTex = new Texture();
	//std::cout << "Lade Textur: " << (ASSET_DIRECTORY + textureFile) << std::endl;
	//skyTex->load((ASSET_DIRECTORY + textureFile).c_str());
    skyTex->load((ASSET_DIRECTORY "Skydome.png"));
	pUnlit->diffuseTexture(skyTex);
    pSkybox = new Model(ASSET_DIRECTORY "Skydome.obj", false);
    pSkybox->shader(pUnlit, true);
    pSkybox->shadowCaster(false);

	Vector pos = Cam.position();
	Matrix skyTransform;
	skyTransform.identity();
	skyTransform.translation(pos.X, pos.Y, pos.Z);
    skyTransform.scale(3, 3, 3);
    pSkybox->transform(skyTransform);

    Models.push_back(pSkybox);


	//directional light
	DirectionalLight* dl = new DirectionalLight();

    dl->position(Vector(0, 50, 50)); 

    std::cout << "directional light " << "X:" << dl->position().X << " Y:" << dl->position().Y << " Z:" << dl->position().Z << std::endl;
    std::cout << "directional light " << "X:" << dl->attenuation().X << " Y:" << dl->attenuation().Y << " Z:" << dl->attenuation().Z << std::endl;


    dl->direction(Vector(-0.5, -1.0, -0.3).normalize());
    dl->color(Color(1.0, 0.95, 0.9));
    dl->castShadows(true);
	ShaderLightMapper::instance().addLight(dl);

}

void Application::createTerrain()
{
    char* file = ASSET_DIRECTORY "heightmap2.png";
    Texture t;
    t.load(file);
    const RGBImage* src = t.getRGBImage();
    unsigned int b = src->width();
    unsigned int h = src->height();
    RGBImage dst(b, h);
    RGBImage::SobelFilter(dst, *src, 10.0f);
    dst.saveToDisk(ASSET_DIRECTORY "mixmap_sobel.bmp");

    char* file2 = ASSET_DIRECTORY "heightmap2.png";
    Texture t2;
    t2.load(file2);
    const RGBImage* src2 = t2.getRGBImage();
    unsigned int b2, h2;
    b2 = src2->width();
    h2 = src2->height();
    RGBImage* pGausFilter = new RGBImage(b2, h2);
    RGBImage::GaussFilter(*pGausFilter, *src2, 10.0f);
    pGausFilter->saveToDisk(ASSET_DIRECTORY "gausfilter.bmp");

    pTerrain = new Terrain();
    TerrainShader* pTerrainShader = new TerrainShader(ASSET_DIRECTORY);
    pTerrain->shader(pTerrainShader, true);
    pTerrain->load(
        ASSET_DIRECTORY "gausfilter.bmp",
        ASSET_DIRECTORY "Sand 1.jpg",
        ASSET_DIRECTORY "Sand 2.jpg",
        ASSET_DIRECTORY "Sand 3.jpg",
        ASSET_DIRECTORY "Sand 4.jpg",
        ASSET_DIRECTORY "mixmap_sobel.bmp"
    );
    pTerrain->width(50);
    pTerrain->depth(50);
    pTerrain->height(10);
	pTerrain->setHeightMap(pGausFilter);

    Models.push_back(pTerrain);

    ConstantShader* pConstShader = new ConstantShader();
    pConstShader->color(Color(0, 1, 0)); // Green lines

    float terrainWidth = 100.0f;
    float terrainDepth = 50;
    float wallHeight = 50.0f;
    float wallThickness = 1.0f;

    /*LineBoxModel* wand = new LineBoxModel(1.0f, 250.0f, 250.0f);
    wand->shader(pConstShader, true);
    Matrix mWand;
    mWand.translation(100, 0, 0 );
	cout << "Wand: " << mWand.translation().X << " " << mWand.translation().Y << mWand.translation().Z << endl;
    wand->transform(mWand);
    Models.push_back(wand);*/

    LineBoxModel* wand = new LineBoxModel(250.0f, 250.0f, 250.0f);
    wand->shader(pConstShader, true);
    Models.push_back(wand);


}

void Application::createPlayer() {
    PhongShader* pPhongShader = new PhongShader(true);
    pTank = new Tank();
    pTank->shader(pPhongShader, false);
    pTank->loadModels(ASSET_DIRECTORY "tank_bottom.dae", ASSET_DIRECTORY "tank_top.dae");

    // Wunschposition in der Mitte des Terrains
    float tankX = 0;
    float tankZ = 0;
    float terrainY = pTerrain->getHeightAt(tankX, tankZ);

	cout << "Panzer Position: X:" << tankX << " Y:" << terrainY << " Z:" << tankZ << endl;

    pTank->setPosition(Vector(tankX, terrainY, tankZ));

    Models.push_back(pTank);
}

void Application::movement() {
    
    if(glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_W) == GLFW_PRESS) {
        pTank->steer(1, 0);
    }
    else if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_S) == GLFW_PRESS) {
        pTank->steer(-1, 0);
    }
    else if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_A) == GLFW_PRESS) {
        pTank->steer(0, 1);
    }
    else if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_D) == GLFW_PRESS) {
        pTank->steer(0, -1);
    } else {
        pTank->steer(0, 0);
	}

}

void Application::aim() {
        double x, y;
        glfwGetCursorPos(glfwGetCurrentContext(), &x, &y);
        Vector pos;
        Vector ray = calc3DRay((float)x, (float)y, pos);

        cout << "Ray: " << ray.X << " " << ray.Y << " " << ray.Z << endl;

        pTank->aim(ray);
}

Vector Application::calc3DRay(float mouseX, float mouseY, Vector& camPos)
{
    // 1. Hole Fenstergröße
    int width, height;
    glfwGetWindowSize(glfwGetCurrentContext(), &width, &height);

    // 2. Mauskoordinaten normalisieren (zu NDC [-1,1])
    float ndcX = (2.0f * mouseX) / width - 1.0f;
    float ndcY = 1.0f - (2.0f * mouseY) / height; // Invertiere Y-Achse

    // 3. Clip-Space Ray (Z = -1 für Blickrichtung, W = 1 für Homogene Koordinaten)
    Vector rayClip(ndcX, ndcY, -1.0f);  // nur XYZ
    Matrix projectionMatrix = Cam.getProjectionMatrix();
    Matrix viewMatrix = Cam.getViewMatrix();

    // 4. Inverse Projection
    Vector rayEye = rayClip;
    if (projectionMatrix.determinat() != 0) {
        Matrix invProj = projectionMatrix.invert();
        rayEye = invProj.transformVec3x3(rayEye);
        rayEye.Z = -1.0f;  // Blickrichtung
    }

    // 5. Inverse View -> in Weltkoordinaten
    Vector rayWorld = rayEye;
    if (viewMatrix.determinat() != 0) {
        Matrix invView = viewMatrix.invert();
        rayWorld = invView.transformVec3x3(rayEye);
    }

    // 6. Normalisieren
    rayWorld.normalize();

    // 7. Position der Kamera
    camPos = Cam.position();

    // 8. Schnitt mit y = 0 Ebene berechnen
    float t = camPos.Y / rayWorld.Y; // ACHTUNG: Division durch 0 prüfen
    if (fabs(rayWorld.Y) < 1e-6) t = 0; // kein Schnitt mit Boden

    Vector intersection = camPos - rayWorld * t;

    return intersection; // Dies ist der Punkt auf dem Boden (y=0)
}
