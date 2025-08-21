//
//  TriangleBoxModel.cpp
//  CGXcode
//
//  Created by Philipp Lensing on 10.10.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "TriangleBoxModel.h"

/*
    // 2. setup index buffer
    IB.begin();
    for( int i=0; i<NumSegZ-1; i++)
        for( int j=0; j<NumSegX-1; j++)
        {
            // first triangle
            unsigned int idx = i*NumSegX +j;
            IB.addIndex(idx + NumSegX);
            IB.addIndex(idx+1);
            IB.addIndex(idx);

            // second triangle
            IB.addIndex( (idx+1) + NumSegX );
            IB.addIndex( idx+1 );
            IB.addIndex( idx + NumSegX );
        }
    IB.end();
    */

TriangleBoxModel::TriangleBoxModel(float Width, float Height, float Depth) : width(Width), height(Height), depth(Depth)
{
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


    // Divide texture horizontally into 4 sections (for left, front, right, back), and vertically into 2 (top and bottom)

    float du = 1.0f / 4.0f;
    float dv = 1.0f / 2.0f;

    // Front face (e.g., second section horizontally, top half)
    side(a, b, c, d, n1, du * 1, 0.0f, du * 2, dv * 1);

    // Back face
    side(h, g, f, e, n2, du * 3, 0.0f, du * 4, dv * 1);

    // Top face
    side(b, f, g, c, n3, du * 1, dv * 1, du * 2, dv * 2);

    // Bottom face
    side(e, a, d, h, n4, du * 1, dv * 0, du * 2, dv * 1);

    // Right face
    side(d, c, g, h, n5, du * 2, dv * 0, du * 3, dv * 1);

    // Left face
    side(e, f, b, a, n6, du * 0, dv * 0, du * 1, dv * 1);


    /*side(a, b, c, d, n1);
    side(h, g, f, e, n2);
    side(b, f, g, c, n3);
    side(e, a, d, h, n4);
    side(d, c, g, h, n5);
    side(e, f, b, a, n6);*/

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
/*
void TriangleBoxModel::side(const Vector& a, const Vector& b, const Vector& c, const Vector& d, const Vector& normale) {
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
*/

void TriangleBoxModel::side(const Vector& a, const Vector& b, const Vector& c, const Vector& d, const Vector& normale, float u0, float v0, float u1, float v1) {
    VB.addNormal(normale);
    VB.addTexcoord0(u0, v1); VB.addVertex(a);
    VB.addTexcoord0(u0, v0); VB.addVertex(b);
    VB.addTexcoord0(u1, v0); VB.addVertex(c);
    VB.addTexcoord0(u1, v1); VB.addVertex(d);
}


void TriangleBoxModel::draw(const BaseCamera& Cam)
{
    BaseModel::draw(Cam);


    VB.activate();
    IB.activate();

    glDrawElements(GL_TRIANGLES, IB.indexCount(), IB.indexFormat(), 0);

    IB.deactivate();
    VB.deactivate();
}