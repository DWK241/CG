
#include "Skybox.h"

Skybox::Skybox(float Width, float Height, float Depth) : width(Width), height(Height), depth(depth) {
    
    float x, y, z;
    x = Width / 2;
    y = Height / 2;
    z = Depth / 2;

    Vector a(-x, -y, z);
    Vector b(-x, y, z);
    Vector c(x, y, z);
    Vector d(x, -y, z);

    Vector e(-x, -y, -z);
    Vector f(-x, y, -z);
    Vector g(x, y, -z);
    Vector h(x, -y, -z);

    Vector n1(0, 0, 1);
    Vector n2(0, 0, -1);
    Vector n3(0, 1, 0);
    Vector n4(0, -1, 0);
    Vector n5(1, 0, 0);
    Vector n6(-1, 0, 0);

    VB.begin();

    side(a, b, c, d, -n1);
    side(h, g, f, e, -n2);
    side(b, f, g, c, -n3);
    side(e, a, d, h, -n4);
    side(d, c, g, h, -n5);
    side(e, f, b, a, -n6);

    VB.end();


    IB.begin();



    //https://www.opengl-tutorial.org/intermediate-tutorials/tutorial-9-vbo-indexing/
    for (int i = 0; i < 6; i++) {

        int index = i * 4; // 4 Vertices f+r die Seiten
        /*
         // first triangle
         IB.addIndex(index + 0);
         IB.addIndex(index + 1);
         IB.addIndex(index + 2);

         // second triangle
         IB.addIndex(index + 0);
         IB.addIndex(index + 2);
         IB.addIndex(index + 3);
 */

        // first triangle beide Dreiecke gegen den Uhrzeiger sinn damit die Textur nach außen angezeigt wird... 
        IB.addIndex(index + 0);
        IB.addIndex(index + 2);
        IB.addIndex(index + 1);

        // second triangle
        IB.addIndex(index + 0);
        IB.addIndex(index + 3);
        IB.addIndex(index + 2);
        
    }



    std::cout << VB.vertexCount() << std::endl;

    IB.end();


}

void Skybox::side(const Vector& a, const Vector& b, const Vector& c, const Vector& d, const Vector& normale) {
    VB.addNormal(normale);
    VB.addTexcoord0(0, 1);
    VB.addVertex(a);
    VB.addTexcoord0(0, 0);
    VB.addVertex(b);
    VB.addTexcoord0(1, 0);
    VB.addVertex(c);
    VB.addTexcoord0(1, 1);
    VB.addVertex(d);
}

// Im Draw-Methodenaufruf
void Skybox::draw(const BaseCamera& Cam) {
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
    VB.activate();
    IB.activate();
    glDrawElements(GL_TRIANGLES, IB.indexCount(), IB.indexFormat(), 0);
    IB.deactivate();
    VB.deactivate();
}