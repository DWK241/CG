#include "Terrain.h"
#include "rgbimage.h"
#include "Terrainshader.h"
#include <algorithm>
#include "Application.h"
using namespace std;
#ifdef WIN32
#define ASSET_DIRECTORY "../../assets/"
#else
#define ASSET_DIRECTORY "../assets/"
#endif
Terrain::Terrain(const char* HeightMap, const char* DetailMap1, const char* DetailMap2, const char* DetailMap3, const char* DetailMap4, const char* MixTex) : Size(10,1,10)
{
    if(HeightMap && DetailMap1 && DetailMap2 && DetailMap3 && DetailMap4 && MixTex)
    {
        bool loaded = load( HeightMap, DetailMap1, DetailMap2, DetailMap3, DetailMap4, MixTex);
        if(!loaded)
            throw std::exception();
    }
}

Terrain::~Terrain()
{
    
}

//Normale berechnen
/*
 
 https://de.wikipedia.org/wiki/Normalenvektor
 https://homepages.thm.de/christ/Start/01Lehre/05CG/aktuell/Vorlesung/CGMv(Rep)11s.pdf
 

 Nach außen gerichtete Normale n:
 n = (P3 – P2) x (P1 – P2)

 */

Vector Terrain::normale(const Vector& a, const Vector& b, const Vector& c) const {
    
    Vector u;
    Vector v;
    Vector n;
    
    u = b - a;
    v = c - a;
    n = u.cross(v);

    return n.normalize();
}

bool Terrain::load( const char* HeightMap, const char* DetailMap1, const char* DetailMap2, const char* DetailMap3, const char* DetailMap4, const char* MixTex)
{
    std::cout << HeightMap << std::endl;
    std::cout << DetailMap1 << std::endl;
    std::cout << DetailMap2 << std::endl;
    std::cout << DetailMap3 << std::endl;
    std::cout << DetailMap4 << std::endl;


    if( !HeightTex.load(HeightMap) )
        return false;
    if( !DetailTex[0].load(DetailMap1) )
        return false;
    if( !DetailTex[1].load(DetailMap2) )
        return false;
    if (!DetailTex[2].load(DetailMap3) )
        return false;
    if (!DetailTex[3].load(DetailMap4) )
        return false;
    if (!this->MixTex.load(MixTex))
        return false;
    // TODO: add code for creating terrain model
    
    rgbImage = HeightTex.getRGBImage();
    welt();
    return true;
}


void Terrain::welt() {
    const int W = rgbImage->width();
    const int H = rgbImage->height();
    const float invWm1 = 1.0f / (W - 1);
    const float invHm1 = 1.0f / (H - 1);

    const float halfX = Size.X * 0.5f;
    const float halfZ = Size.Z * 0.5f;

    //Height Vertex-Position
    std::vector<float>    heightData(W * H);
    std::vector<Vector>   verts(W * H);
    // einlesen der heighjtmap
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            Color c = rgbImage->getPixelColor(x, y);
            heightData[y * W + x] = (c.R + c.G + c.B) / 3.0f * Size.Y;
        }
    }
    //koordinaten berechnen
    for (int y = 0; y < H; ++y) {
        float pz = y * invHm1 * Size.Z - halfZ;
        for (int x = 0; x < W; ++x) {
            float px = x * invWm1 * Size.X - halfX;
            verts[y * W + x] = Vector(px, heightData[y * W + x], pz);
        }
    }

    // Normalen berechnen
    std::vector<Vector> normals(W * H, Vector(0.0f, 0.0f, 0.0f));
    for (int y = 0; y < H - 1; ++y) {
        for (int x = 0; x < W - 1; ++x) {
            int i0 = y * W + x;
            int i1 = y * W + (x + 1);
            int i2 = (y + 1) * W + x;
            int i3 = (y + 1) * W + (x + 1);
            // Dreieck (i0, i2, i1)
            {
                Vector e1 = verts[i2] - verts[i0];
                Vector e2 = verts[i1] - verts[i0];
                Vector fn = e1.cross(e2);
                normals[i0] += fn;
                normals[i2] += fn;
                normals[i1] += fn;
            }
            // Dreieck (i1, i2, i3)
            {
                Vector e1 = verts[i2] - verts[i1];
                Vector e2 = verts[i3] - verts[i1];
                Vector fn = e1.cross(e2);
                normals[i1] += fn;
                normals[i2] += fn;
                normals[i3] += fn;
            }
        }
    }
    
    for (auto& n : normals)
        n.normalize();

    VB.begin();
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            int idx = y * W + x;

            // Texture-Coordinates
            float u0 = x * invWm1;
            float v0 = y * invHm1;
            float u1 = u0 * 100.0f;
            float v1 = v0 * 100.0f;

            VB.addNormal(normals[idx]);
            VB.addTexcoord0(u0, v0);
            VB.addTexcoord1(u1, v1);
            VB.addVertex(verts[idx]);
        }
    }
    VB.end();

    IB.begin();
    for (int y = 0; y < H - 1; ++y) {
        for (int x = 0; x < W - 1; ++x) {
            int i0 = y * W + x;
            int i1 = y * W + (x + 1);
            int i2 = (y + 1) * W + x;
            int i3 = (y + 1) * W + (x + 1);
            // erstes Dreieck 
            IB.addIndex(i0);
            IB.addIndex(i2);
            IB.addIndex(i1);
            // zweites Dreieck 
            IB.addIndex(i1);
            IB.addIndex(i2);
            IB.addIndex(i3);
        }
    }
    IB.end();
}

float Terrain::getHeightAt(float x, float z) {

	float u = x / width();
	float v = z / depth();

    int mapw = heightmap->width();
    int maph = heightmap->height();

	u = max(0.0f, min(1.0f, u));
    v = max(0.0f, min(1.0f, v));

    int px = (int)(u * (mapw - 1));
    int pz = (int)(v * (maph - 1));

    Color col = heightmap->getPixelColor(px, pz);
    float gray = (col.R + col.G + col.B) / 3.0f;

    return gray * height(); 
}

void Terrain::shader( BaseShader* shader, bool deleteOnDestruction )
{
    BaseModel::shader(shader, deleteOnDestruction);
}

void Terrain::draw(const BaseCamera& Cam)
{
    applyShaderParameter();
    BaseModel::draw(Cam);
    VB.activate();
    IB.activate();

    glDrawElements(GL_TRIANGLES, IB.indexCount(), IB.indexFormat(), 0);

    IB.deactivate();
    VB.deactivate();
}

void Terrain::applyShaderParameter()
{
    TerrainShader* Shader = dynamic_cast<TerrainShader*>(BaseModel::shader());
    if(!Shader)
        return;
    
    Shader->mixTex(&MixTex);
    for (int i = 0; i < TerrainShader::DETAILTEX_COUNT; i++)
        Shader->detailTex(i, &DetailTex[i]);
    Shader->scaling(Size);
    //Shader->size(Size);

    
    // TODO: add additional parameters if needed..
}
