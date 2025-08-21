//
//  Model.cpp
//  ogl4
//
//  Created by Philipp Lensing on 21.09.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "Model.h"
#include "phongshader.h"
#include <list>
#include <cfloat>

Model::Model() : pMeshes(NULL), MeshCount(0), pMaterials(NULL), MaterialCount(0)
{
    
}

Model::Model(const char* ModelFile, bool FitSize) : pMeshes(NULL), MeshCount(0), pMaterials(NULL), MaterialCount(0)
{
                
    bool ret = load(ModelFile , FitSize);
    if(!ret)
        throw std::exception();
}

Model::~Model()
{
    delete[] pMeshes;
    delete[] pMaterials;
    deleteNodes(&RootNode);
}

void Model::deleteNodes(Node* pNode)
{
    if(!pNode)
        return;
    for(unsigned int i=0; i<pNode->ChildCount; ++i)
        deleteNodes(&(pNode->Children[i]));
    if(pNode->ChildCount>0)
        delete [] pNode->Children;
    if(pNode->MeshCount>0)
        delete [] pNode->Meshes;
}

bool Model::load(const char* ModelFile, bool FitSize)
{
    
    const aiScene* pScene = aiImportFile( ModelFile,aiProcessPreset_TargetRealtime_Fast | aiProcess_TransformUVCoords );
    
    if(pScene==NULL || pScene->mNumMeshes<=0)
        return false;
    
    Filepath = ModelFile;
    Path = Filepath;
    size_t pos = Filepath.rfind('/');
    if(pos == std::string::npos)
        pos = Filepath.rfind('\\');
    if(pos !=std::string::npos)
        Path.resize(pos+1);
    
    loadMeshes(pScene, FitSize);
    loadMaterials(pScene);
    loadNodes(pScene);
    
    return true;
}

//https://learnopengl.com/Model-Loading/Assimp

void Model::processNodeForMeshes(const aiNode* node, const aiScene* pScene, float scaleFactor) {

    //Wann braucht man das? aiMatrix4x4 nodeTransform = node->mTransformation;

    // Process each mesh associated with this node
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        // Access each mesh that is associated with the current node(node).
        int meshIndex = node->mMeshes[i];
        
        //Retrieve the mesh’s data from Assimp’s scene structure (pScene).
        aiMesh* mesh = pScene->mMeshes[meshIndex];

        //Link it to the mesh structure (modelMesh) in pMeshes
        Mesh& modelMesh = pMeshes[meshIndex];  // Reference to the current mesh in pMeshes

        modelMesh.MaterialIdx = mesh->mMaterialIndex;  // Store material index

        modelMesh.VB.begin();

        // Process vertices, normals, and texture coordinates
        for (unsigned int v = 0; v < mesh->mNumVertices; v++) {
            
            
            if (mesh->HasNormals()) {
                aiVector3D transformedNormal = /*nodeTransform **/ mesh->mNormals[v];
                Vector normal(transformedNormal.x, transformedNormal.y, transformedNormal.z);
                modelMesh.VB.addNormal(normal.X, normal.Y, normal.Z);
            }

            // Add texture coordinates if available
            if (mesh->HasTextureCoords(0)) {                       //Be Careful here u have to add "1-" because in Opengl is starts from up to down
                modelMesh.VB.addTexcoord0(mesh->mTextureCoords[0][v].x, 1- mesh->mTextureCoords[0][v].y);
            }

            // Transform vertex position
            aiVector3D transformedPos = /*nodeTransform **/ mesh->mVertices[v];
            Vector pos(transformedPos.x * scaleFactor, transformedPos.y * scaleFactor, transformedPos.z * scaleFactor);
            modelMesh.VB.addVertex(pos.X, pos.Y, pos.Z);
        }
        modelMesh.VB.end();

        // Process indices for each face
        modelMesh.IB.begin();
        for (unsigned int f = 0; f < mesh->mNumFaces; f++) {
            aiFace face = mesh->mFaces[f];
            assert(face.mNumIndices == 3);  // Ensure the face is a triangle
            for (unsigned int j = 0; j < face.mNumIndices; j++) {
                modelMesh.IB.addIndex(face.mIndices[j]);
            }
        }
        modelMesh.IB.end();
    }
    // Recursively process each child node
    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        processNodeForMeshes(node->mChildren[i], pScene, scaleFactor);
    }
}

void Model::loadMeshes(const aiScene* pScene, bool FitSize) {
    assert(pScene->mNumMeshes > 0); //there gotta be something to be loaded 
    MeshCount = pScene->mNumMeshes;
    pMeshes = new Mesh[MeshCount];  // Allocate array for meshes

    float scaleFactor = 1.0f;

    // Benutzerdefinierte Skalierung anwenden
    if (Scale != 1.0f) {
        scaleFactor = Scale;
    }
    else if (FitSize) {
        AABB boundingBox;
        calcBoundingBox(pScene, boundingBox);
        Vector boxSize = boundingBox.size();
        if (boxSize.X != 0 || boxSize.Y != 0 || boxSize.Z != 0) {
            float maxDimension = std::max(boxSize.X, std::max(boxSize.Y, boxSize.Z));
            scaleFactor = 30.0f / maxDimension;  // Scale to fit within a 5-unit box
        }
    }
    // Traverse the node hierarchy starting from the root node
    processNodeForMeshes(pScene->mRootNode, pScene, scaleFactor);
}
void Model::loadMaterials(const aiScene* pScene)
{
    MaterialCount = pScene->mNumMaterials;
    pMaterials = new Material[MaterialCount];

    for (int i = 0; i < MaterialCount; i++) {
        aiMaterial* srcMaterial = pScene->mMaterials[i];
        Material& destMaterial = pMaterials[i]; //the corresponding Material object in pMaterials where we store the material properties.

        aiColor4D tempColor;
        //https://stackoverflow.com/questions/27517114/loading-mtl-colors-using-assimp

        if (aiReturn_SUCCESS == aiGetMaterialColor(srcMaterial, AI_MATKEY_COLOR_DIFFUSE, &tempColor)) {
            destMaterial.DiffColor = Color(tempColor.r, tempColor.g, tempColor.b);
        }
        else {
            destMaterial.DiffColor = Color(1,1,1); // Default white
        }
        if (0x0 == aiGetMaterialColor(srcMaterial, AI_MATKEY_COLOR_SPECULAR, &tempColor)) {
            destMaterial.SpecColor = Color(tempColor.r, tempColor.g, tempColor.b);
        }
        else {
            destMaterial.SpecColor = Color(0.3f, 0.3f, 0.3f); // Default light gray
        }
        if (AI_SUCCESS == aiGetMaterialColor(srcMaterial, AI_MATKEY_COLOR_AMBIENT, &tempColor)) {
            destMaterial.AmbColor = Color(tempColor.r, tempColor.g, tempColor.b);
        }
        else {
            destMaterial.AmbColor = Color(0.0f, 0.0f, 0.0f); // Default black
        }
        if (srcMaterial->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
            aiString textureFilename;
            //https://stackoverflow.com/questions/59258084/assimp-how-do-you-import-a-mesh-with-textures-using-any-file-format
            if (AI_SUCCESS == srcMaterial->GetTexture(aiTextureType_DIFFUSE, 0, &textureFilename)) {
                std::string fullTexturePath = Path + textureFilename.C_Str();

                destMaterial.DiffTex = Texture::LoadShared(fullTexturePath.c_str());
            }
        }
        else {
            destMaterial.DiffTex = nullptr; // No texture, set to null
        }
    }
}

void Model::calcBoundingBox(const aiScene* pScene, AABB& Box)
{
    //variables to store max and min
    Box.Min = Vector(FLT_MAX, FLT_MAX, FLT_MAX);
    Box.Max = Vector(-FLT_MAX, -FLT_MAX, -FLT_MAX);

    for (unsigned int i = 0; i < pScene->mNumMeshes; ++i) {
        //Assign all meshes in the scene into a variable
        aiMesh* mesh = pScene->mMeshes[i];
        for (unsigned int v = 0; v < mesh->mNumVertices; ++v) {
            aiVector3D vertex = mesh->mVertices[v]; //go through each vertex and compares it to set it max or min

            // Update Box.Min
            Box.Min.X = std::min(Box.Min.X, vertex.x);
            Box.Min.Y = std::min(Box.Min.Y, vertex.y);
            Box.Min.Z = std::min(Box.Min.Z, vertex.z);

            // Update Box.Max
            Box.Max.X = std::max(Box.Max.X, vertex.x);
            Box.Max.Y = std::max(Box.Max.Y, vertex.y);
            Box.Max.Z = std::max(Box.Max.Z, vertex.z);
        }
    }
}

void Model::loadNodes(const aiScene* pScene)
{
    deleteNodes(&RootNode);
    copyNodesRecursive(pScene->mRootNode, &RootNode);
}

void Model::copyNodesRecursive(const aiNode* paiNode, Node* pNode)
{
    pNode->Name = paiNode->mName.C_Str();
    pNode->Trans = convert(paiNode->mTransformation);
    
    if(paiNode->mNumMeshes > 0)
    {
        pNode->MeshCount = paiNode->mNumMeshes;
        pNode->Meshes = new int[pNode->MeshCount];
        for(unsigned int i=0; i<pNode->MeshCount; ++i)
            pNode->Meshes[i] = (int)paiNode->mMeshes[i];
    }
    
    if(paiNode->mNumChildren <=0)
        return;
    
    pNode->ChildCount = paiNode->mNumChildren;
    pNode->Children = new Node[pNode->ChildCount];
    for(unsigned int i=0; i<paiNode->mNumChildren; ++i)
    {
        copyNodesRecursive(paiNode->mChildren[i], &(pNode->Children[i]));
        pNode->Children[i].Parent = pNode;
    }
}

void Model::applyMaterial( unsigned int index)
{
    if(index>=MaterialCount)
        return;
    
    PhongShader* pPhong = dynamic_cast<PhongShader*>(shader());
    if(!pPhong) {
        //std::cout << "Model::applyMaterial(): WARNING Invalid shader-type. Please apply PhongShader for rendering models.\n";
        return;
    }
    
    Material* pMat = &pMaterials[index];
    pPhong->ambientColor(pMat->AmbColor);
    pPhong->diffuseColor(pMat->DiffColor);
    pPhong->specularExp(pMat->SpecExp);
    pPhong->specularColor(pMat->SpecColor);
    pPhong->diffuseTexture(pMat->DiffTex);
}

void Model::draw(const BaseCamera& Cam)
{
    if(!pShader) {
        std::cout << "BaseModel::draw() no shader found" << std::endl;
        return;
    }
    pShader->modelTransform(transform());
    
    std::list<Node*> DrawNodes;
    DrawNodes.push_back(&RootNode);
    
    while(!DrawNodes.empty())
    {
        Node* pNode = DrawNodes.front();
        Matrix GlobalTransform;
        
        if(pNode->Parent != NULL)
            pNode->GlobalTrans = pNode->Parent->GlobalTrans * pNode->Trans;
        else
            pNode->GlobalTrans = transform() * pNode->Trans;
        
        pShader->modelTransform(pNode->GlobalTrans);
    
        for(unsigned int i = 0; i<pNode->MeshCount; ++i )
        {
            Mesh& mesh = pMeshes[pNode->Meshes[i]];
            mesh.VB.activate();
            mesh.IB.activate();
            applyMaterial(mesh.MaterialIdx);
            pShader->activate(Cam);
            glDrawElements(GL_TRIANGLES, mesh.IB.indexCount(), mesh.IB.indexFormat(), 0);
            mesh.IB.deactivate();
            mesh.VB.deactivate();
        }
        for(unsigned int i = 0; i<pNode->ChildCount; ++i )
            DrawNodes.push_back(&(pNode->Children[i]));
        
        DrawNodes.pop_front();
    }
}

Matrix Model::convert(const aiMatrix4x4& m)
{
    return Matrix(m.a1, m.a2, m.a3, m.a4,
                  m.b1, m.b2, m.b3, m.b4,
                  m.c1, m.c2, m.c3, m.c4,
                  m.d1, m.d2, m.d3, m.d4);
}


void Model::setScale(float scale)
{
    Scale = scale;
}

