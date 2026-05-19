#pragma once
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <iostream>
#include "Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
class Object
{
private:
   
	std::vector<Mesh*>meshes;
    glm::mat4 model;
    
public:
	
    Object() { model = glm::mat4(1.0); };
    Object(glm::mat4 modelToSet): model(modelToSet) { };
	unsigned int getNumVertex(int idx) const { return this->meshes[idx]->getNumVertex(); }
    unsigned int getNumFaces(int idx) const { return this->meshes[idx]->getNumFaces(); }
    const float* getVertexPos(int idx) const { return this->meshes[idx]->getVertexPos(); }
    const unsigned int* getFaces(int idx) const { return this->meshes[idx]->getFaces(); }
    const float* getVertexColor(int idx) const { return this->meshes[idx]->getVertexColor(); }
    const float* getVertexNormal(int idx) const { return this->meshes[idx]->getVertexNormal(); }
    const float* getVertexTexCoord(int idx) const { return this->meshes[idx]->getVertexTexCoord(); }
    Mesh* getMesh(int idx) { return this->meshes[idx]; }
    glm::mat4 getModelMatrix() { return this->model; }

    void setModelMatrix(glm::mat4 modelToSet) { this->model = modelToSet; }

    void pushMesh(Mesh* mesh) { this->meshes.push_back(mesh); }
    int numMeshes() const { return this->meshes.size(); }


};

