#pragma once
class Mesh
{
private:
    unsigned int numVertex;
    unsigned int numFaces;
    float* vertexPos;
    unsigned int* faces;
    float* vertexColor;
    float* vertexNormal;
    float* vertexTexCoord;

    //VAO
    unsigned int vao;
    //VBOs que forman parte del objeto
    unsigned int posVBO;
    unsigned int colorVBO;
    unsigned int normalVBO;
    unsigned int texCoordVBO;
    unsigned int triangleIndexVBO;

    //Texturas
    unsigned int colorTexId;

public:
    Mesh(unsigned int numVertex, unsigned int numFaces, float* vertexPos, unsigned int* faces,
        float* vertexColor, float* vertexNormal, float* vertexTexCoord)
        : numVertex(numVertex), numFaces(numFaces), vertexPos(vertexPos), faces(faces),
        vertexColor(NULL), vertexNormal(vertexNormal), vertexTexCoord(vertexTexCoord) {}

    unsigned int getNumVertex() const { return numVertex; }
    unsigned int getNumFaces() const { return numFaces; }
    float* getVertexPos() const { return vertexPos; }
    unsigned int* getFaces() const { return faces; }
    float* getVertexColor() const { return vertexColor; }
    float* getVertexNormal() const { return vertexNormal; }
    float* getVertexTexCoord() const { return vertexTexCoord; }

    unsigned int getVao()  { return vao;}

    unsigned int getPosVBO()  {return posVBO;}

    unsigned int getColorVBO()  { return colorVBO; }

    unsigned int getNormalVBO()  { return normalVBO; }

    unsigned int getTexCoordVBO()  { return texCoordVBO; }

    unsigned int getTriangleIndexVBO()  { return triangleIndexVBO; }

    unsigned int* getVaoDirection() { return &vao; }

    unsigned int* getPosVBODirection() { return &posVBO; }

    unsigned int* getColorVBODirection() { return &colorVBO; }

    unsigned int* getNormalVBODirection() { return &normalVBO; }

    unsigned int* getTexCoordVBODirection() { return &texCoordVBO; }

    unsigned int* getTriangleIndexVBODirection() { return &triangleIndexVBO; }

    unsigned int getColorTexId() const { return this->colorTexId; }

    void setNumVertex(unsigned int numVertex) { this->numVertex = numVertex; }
    void setNumFaces(unsigned int numFaces) { this->numFaces = numFaces; }
    void setVertexPos(float* vertexPos) { this->vertexPos = vertexPos; }
    void setFaces(unsigned int* faces) { this->faces = faces; }
    void setVertexColor(float* vertexColor) { this->vertexColor = vertexColor; }
    void setVertexNormal(float* vertexNormal) { this->vertexNormal = vertexNormal; }
    void setVertexTexCoord(float* vertexTexCoord) { this->vertexTexCoord = vertexTexCoord; }
    void setColorTexId(unsigned int colorTexIdToSet) { this->colorTexId = colorTexIdToSet; }
};

