//FINAAAL
#include "BOX.h"
#include "auxiliar.h"
#include "PLANE.h"

#include <gl/glew.h>
#define SOLVE_FGLUT_WARNING
#include <gl/freeglut.h>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <cstdlib>
#include "Camera.h"
#include "Particle.h"
#include <assimp/Importer.hpp>
#include "Object.h"

#define RAND_SEED 31415926
#define SCREEN_SIZE 500,500

//////////////////////////////////////////////////////////////
// Datos que se almacenan en la memoria de la CPU
//////////////////////////////////////////////////////////////
//Importer
bool DoTheImportThing(const std::string& pFile, Object& obj);
const aiScene* sc; //scene

//Matrices
glm::mat4	proj = glm::mat4(1.0f);
Camera camera = Camera();
glm::mat4	model = glm::mat4(1.0f);

//Planos de la matriz de perspectiva

float nearPlane;
float farPlane;



//////////////////////////////////////////////////////////////
// Variables que nos dan acceso a Objetos OpenGL
//////////////////////////////////////////////////////////////
float angle = 0.0f;

//Motion blur y DOF
float motionBlurFactor = 0.5f;
float focalDistance = -25;
float maxFactorDistance = 1.0 / 5.0;

unsigned int uFocalDistance;
unsigned int uMaxFactorDistance;

//VAO
unsigned int vao;
unsigned int planeVAO;

//VBOs que forman parte del objeto
unsigned int posVBO;
unsigned int colorVBO;
unsigned int normalVBO;
unsigned int texCoordVBO;
unsigned int triangleIndexVBO;

unsigned int planeVertexVBO;

unsigned int colorTexId;
unsigned int emiTexId;

//Por definir
unsigned int vshader;
unsigned int fshader;
unsigned int program;

//Variables Uniform
int uModelViewMat;
int uModelViewProjMat;
int uNormalMat;

//Texturas Uniform
int uColorTex;
int uEmiTex;
unsigned int uVertexTexPP;
int uDepthTexPP;


//Atributos
int inPos;
int inColor;
int inNormal;
int inTexCoord;

//Acceso a shaders PP

unsigned int postProccesVShader;
unsigned int postProccesFShader;
unsigned int postProccesProgram;

unsigned int bloomVShader;
unsigned int bloomFShader;
unsigned int bloomProgram;

unsigned int saturationVShader;
unsigned int saturationFShader;
unsigned int saturationProgram;

//variables que nos darán acceso al objeto cuadrado
unsigned int fbo;
unsigned int colorBuffTexId; //Una textura para color y una para el brilllo
unsigned int brightBuffTexId; //Una textura para color y una para el brilllo
unsigned int depthBuffTexId;
unsigned int vertexBuffTexId;

unsigned int bloomFBO[2];
unsigned int bloomTexId[2];

unsigned int saturationFBO;
unsigned int saturationTexId;
//Variables para el control de bloom



//Uniform´de postptocesos
unsigned int uColorTexPP;
unsigned int uBrightTexPP; //Uniform de la tex de brillo
unsigned int uBloomTexPP; //Uniform del bloom
unsigned int uSaturationPP;

unsigned int uSaturationValue;

//Control de la saturación
float saturation;

//Modo blending
bool blending = false;

//Atributos
int inPosPP;

//Variables de las partículas
Particle p;
glm::vec3 emitterPosition = glm::vec3(0.0f, 3.0f, 0.0f);
float particleSpawnRate = 5.0f;
float lastSpawnTime = 0.0f;
float maxParticleLifeTime = 5.0f;

float timeCounter = 0.0f;

std::vector<Particle> particles;

//Objetos
std::vector<Object> objects;
Object coraline = Object();
Object suelo = Object(glm::translate(glm::mat4(1.0), glm::vec3(0, -0.6, 0)));
Object mesa = Object(glm::translate(scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 0.1f)), glm::vec3(0, 0, 10)));
Object llave = Object(glm::rotate(glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 0.1f)), glm::vec3(0, 20, -5)), glm::radians(90.0f), glm::vec3(1, 0, 0)));
Object silla = Object(glm::rotate(glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(0.05, 0.05, 0.05)), glm::vec3(0, 0, 60)), glm::radians(180.0f), glm::vec3(0, 2, 0)));
Object ojoPalanca = Object(glm::rotate(glm::translate(scale(glm::mat4(1.0f), glm::vec3(0.0025f, 0.0025f, 0.0025f)), glm::vec3(0, 490, 600)), glm::radians(90.0f), glm::vec3(-1, 0, 0)));
Object ojoEstrella = Object(glm::rotate(glm::translate(scale(glm::mat4(1.0f), glm::vec3(0.001875f, 0.001875f, 0.001875f)), glm::vec3(133.33, 660, 800)), glm::radians(90.0f), glm::vec3(-1, 0, 0)));
Object ojoAnillo = Object(glm::translate(scale(glm::mat4(1.0f), glm::vec3(0.01f, 0.01f, 0.01f)), glm::vec3(0, 95, 100)));
Object mascara = Object(glm::rotate(glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(0.06, 0.06, 0.06)), glm::vec3(0, 22, 43)), glm::radians(90.0f), glm::vec3(-1, 0, 0)));
Object armario = Object(glm::rotate(glm::translate(scale(glm::mat4(0.0005f), glm::vec3(0.003f, 0.003f, 0.003f)), glm::vec3(-1100, 420, 540)), glm::radians(90.0f), glm::vec3(0, 1, 0)));
Object sofa = Object(glm::rotate(glm::translate(scale(glm::mat4(0.0005f), glm::vec3(0.0015f, 0.0015f, 0.0015f)), glm::vec3(2000, -820, 900)), glm::radians(90.0f), glm::vec3(0, -1, 0)));


Particle luciernaga = Particle();

//Variables destinadas a las máscaras de convolución
unsigned int uConvolutionMatrix;
unsigned int uMaskFactor;


const GLfloat v1[] = {
			1.0, 2.0, 3.0, 2.0, 1.0,
			2.0, 3.0, 4.0, 3.0, 2.0,
			3.0, 4.0, 5.0, 4.0, 3.0,
			2.0, 3.0, 4.0, 3.0, 2.0,
			1.0, 2.0, 3.0, 2.0, 1.0 };

 GLfloat convolutionMatrix[] = { //Filtro nulo
			0.0, 0.0, 0.0, 0.0, 0.0,
			0.0, 0.0, 0.0, 0.0, 0.0,
			0.0, 0.0, 1.0, 0.0, 0.0,
			0.0, 0.0, 0.0, 0.0, 0.0,
			0.0, 0.0, 0.0, 0.0, 0.0 };

const GLfloat v2[] = { //Filtro de desenfoque
		1.0 / 273.0,  4.0 / 273.0,  7.0 / 273.0,  4.0 / 273.0,  1.0 / 273.0,
		4.0 / 273.0, 16.0 / 273.0, 26.0 / 273.0, 16.0 / 273.0,  4.0 / 273.0,
		7.0 / 273.0, 26.0 / 273.0, 41.0 / 273.0, 26.0 / 273.0,  7.0 / 273.0,
		4.0 / 273.0, 16.0 / 273.0, 26.0 / 273.0, 16.0 / 273.0,  4.0 / 273.0,
		1.0 / 273.0,  4.0 / 273.0,  7.0 / 273.0,  4.0 / 273.0,  1.0 / 273.0 };

const GLfloat v3[] = { //Filtro de bordes marcados
		0.0, 0.0, -1.0, 0.0, 0.0,
		0.0, -1.0, -2.0, -1.0, 0.0,
		-1.0, -2.0, 17.0, -2.0, -1.0,
		0.0, -1.0, -2.0, -1.0, 0.0,
		0.0, 0.0, -1.0, 0.0, 0.0 };

const GLfloat v4[] = { //Filtro oscurecido
		-1.0, -1.0, 2.0, -1.0, -1.0,
		-1.0,  2.0, 4.0,  2.0, -1.0,
		2.0,  4.0, 8.0,  4.0,  2.0,
		-1.0,  2.0, 4.0,  2.0, -1.0,
		-1.0, -1.0, 2.0, -1.0, -1.0 };

const GLfloat v5[] = { //Filtro "creepy"
		-5.0 / 240.0, -4.0 / 240.0, 0.0 / 240.0, 4.0 / 240.0, 5.0 / 240.0,
		-8.0 / 240.0, -10.0 / 240.0, 0.0 / 240.0, 10.0 / 240.0, 8.0 / 240.0,
		-10.0 / 240.0, -20.0 / 240.0, 0.0 / 240.0, 20.0 / 240.0, 10.0 / 240.0,
		-8.0 / 240.0, -10.0 / 240.0, 0.0 / 240.0, 10.0 / 240.0, 8.0 / 240.0,
		-5.0 / 240.0, -4.0 / 240.0, 0.0 / 240.0, 4.0 / 240.0, 5.0 / 240.0 };

const GLfloat v0[] = { //Filtro original
		1.0, 2.0, 3.0, 2.0, 1.0,
		2.0, 3.0, 4.0, 3.0, 2.0,
		3.0, 4.0, 5.0, 4.0, 3.0,
		2.0, 3.0, 4.0, 3.0, 2.0,
		1.0, 2.0, 3.0, 2.0, 1.0
};

float maskFactorCalc(const GLfloat convmatrix[])
{
	float result = 0;
	for (int i = 0; i < sizeof(convolutionMatrix) / sizeof(*convolutionMatrix); i++)
	{
		result += fabs(convmatrix[i]);
	}
	if (result != 0) result = 1.0f / result;
	return result;
}
GLfloat maskFactor = maskFactorCalc(convolutionMatrix);



//////////////////////////////////////////////////////////////
// Funciones auxiliares
//////////////////////////////////////////////////////////////

//Declaración de CB
void renderFunc();
void renderObj(Mesh* mesh, glm::mat4 model);
void resizeFunc(int width, int height);
void idleFunc();
void keyboardFunc(unsigned char key, int x, int y);
void mouseFunc(int button, int state, int x, int y);
void mousePassMoveFunc(int x, int y);

void renderCube();

//Funciones de inicialización y destrucción
void initContext(int argc, char** argv);
void initOGL();
void initShaderFw(const char *vname, const char *fname);
void initShaderPP(const char *vname, const char *fname);
void initShaderSaturation(const char* vname, const char* fname);
void initShaderBloom(const char *vname, const char *fname);
void initObj();
void initObj(Object obj);
void initPlane();
void initFBO();
void initBloomFBO();
void resizeFBO(unsigned int w, unsigned int h);
void destroy();
void spawnParticles(float deltaTime);
void updateParticles(float deltaTime);
void renderParticles();

//Carga el shader indicado, devuele el ID del shader
//!Por implementar
GLuint loadShader(const char *fileName, GLenum type);

//Crea una textura, la configura, la sube a OpenGL,
//y devuelve el identificador de la textura
//!!Por implementar
unsigned int loadTex(const char *fileName);

//////////////////////////////////////////////////////////////
// Nuevas variables auxiliares
//////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////
// Nuevas funciones auxiliares
//////////////////////////////////////////////////////////////
//!!Por implementar


int main(int argc, char** argv)
{
	std::locale::global(std::locale("spanish"));// acentos ;)

	initContext(argc, argv);
	initOGL();
	initShaderFw("../shaders_P4/fwRendering.v1.vert", "../shaders_P4/fwRendering.v1.frag");
	initShaderPP("../shaders_P4/postProcessing.v1.vert", "../shaders_P4/postProcessing.v1.frag");
	initShaderBloom("../shaders_P4/bloom.vert", "../shaders_P4/bloom.frag");
	initShaderSaturation("../shaders_P4/saturation.vert", "../shaders_P4/saturation.frag");

	DoTheImportThing("../modelos_3d/coraline/Coraline.obj", coraline);
	DoTheImportThing("../modelos_3d/llave/llave.obj", llave);
	DoTheImportThing("../modelos_3d/mesaLibelula/libelula.obj", mesa);
	DoTheImportThing("../modelos_3d/suelo/suelo.obj", suelo);
	DoTheImportThing("../modelos_3d/ojoanillo/ojoanillo.obj", ojoAnillo);
	DoTheImportThing("../modelos_3d/silla/sillaTexturizada.obj", silla);
	DoTheImportThing("../modelos_3d/ojo palanca/ojo palanca coche.obj", ojoPalanca);
	DoTheImportThing("../modelos_3d/ojo estrella+texturas/ojo estrella.obj", ojoEstrella);
	DoTheImportThing("../modelos_3d/mascara+texturas/mascara.obj", mascara);
	DoTheImportThing("../modelos_3d/armario/armario.obj", armario);
	DoTheImportThing("../modelos_3d/sofa/sofa.obj", sofa);

	DoTheImportThing("../modelos_3d/luciernaga/luciernaga.obj", luciernaga);

	initObj(suelo);
	initObj(mesa);
	initObj(coraline);
	initObj(llave);
	initObj(ojoAnillo);
	initObj(silla);
	initObj(ojoPalanca);
	initObj(ojoEstrella);
	initObj(mascara);
	initObj(armario);
	initObj(sofa);
	initObj(luciernaga);


	coraline.getMesh(0)->setColorTexId(loadTex("../modelos_3d/coraline/texturas_coraline/__auto_4.png"));
	coraline.getMesh(1)->setColorTexId(loadTex("../modelos_3d/coraline/texturas_coraline/__auto_1.png"));
	coraline.getMesh(2)->setColorTexId(loadTex("../modelos_3d/coraline/texturas_coraline/__auto_2.png"));
	coraline.getMesh(3)->setColorTexId(loadTex("../modelos_3d/coraline/texturas_coraline/__auto_.png"));

	ojoAnillo.getMesh(1)->setColorTexId(loadTex("../modelos_3d/ojoanillo/piedra.png"));
	ojoAnillo.getMesh(0)->setColorTexId(loadTex("../modelos_3d/ojoanillo/anillo.png"));

	llave.getMesh(1)->setColorTexId(loadTex("../modelos_3d/llave/negro.png"));
	llave.getMesh(0)->setColorTexId(loadTex("../modelos_3d/llave/turquesa.png"));

	mesa.getMesh(0)->setColorTexId(loadTex("../modelos_3d/mesaLibelula/mesa-color.png"));
	mesa.getMesh(25)->setColorTexId(loadTex("../modelos_3d/mesaLibelula/patas-color.png"));
	mesa.getMesh(27)->setColorTexId(loadTex("../modelos_3d/llave/negro.png"));

	suelo.getMesh(0)->setColorTexId(loadTex("../modelos_3d/suelo/moqueta.jpg"));


	silla.getMesh(0)->setColorTexId(loadTex("../modelos_3d/silla/Material__111-color.png"));
	silla.getMesh(1)->setColorTexId(loadTex("../modelos_3d/silla/alas-color.png"));
	silla.getMesh(2)->setColorTexId(loadTex("../modelos_3d/silla/cabeza-color.png"));

	ojoPalanca.getMesh(0)->setColorTexId(loadTex("../modelos_3d/ojo palanca/wire_197224162-color.png"));

	ojoEstrella.getMesh(0)->setColorTexId(loadTex("../modelos_3d/ojo estrella+texturas/wire_200159182-color.png"));

	mascara.getMesh(0)->setColorTexId(loadTex("../modelos_3d/mascara+texturas/mascara-color.png"));
	mascara.getMesh(1)->setColorTexId(loadTex("../modelos_3d/mascara+texturas/tornillosArriba-color.png"));
	mascara.getMesh(2)->setColorTexId(loadTex("../modelos_3d/mascara+texturas/frnaki-color.png"));
	mascara.getMesh(3)->setColorTexId(loadTex("../modelos_3d/mascara+texturas/4torn-color.png"));
	mascara.getMesh(4)->setColorTexId(loadTex("../modelos_3d/mascara+texturas/manivela-color.png"));
	mascara.getMesh(5)->setColorTexId(loadTex("../modelos_3d/mascara+texturas/ventana-color.png"));
	mascara.getMesh(6)->setColorTexId(loadTex("../modelos_3d/mascara+texturas/ojo-color.png"));

	armario.getMesh(0)->setColorTexId(loadTex("../modelos_3d/armario/wire_103064016-color.png"));
	armario.getMesh(3)->setColorTexId(loadTex("../modelos_3d/armario/wire_041023005-color.png"));
	armario.getMesh(2)->setColorTexId(loadTex("../modelos_3d/armario/wire_000000000-color.png"));
	armario.getMesh(1)->setColorTexId(loadTex("../modelos_3d/armario/wire_191148096-color.png"));
	armario.getMesh(4)->setColorTexId(loadTex("../modelos_3d/armario/wire_000000000-color.png"));
	armario.getMesh(5)->setColorTexId(loadTex("../modelos_3d/armario/wire_000000000-color.png"));

	sofa.getMesh(1)->setColorTexId(loadTex("../modelos_3d/sofa/wire_125040136-color.png"));
	sofa.getMesh(2)->setColorTexId(loadTex("../modelos_3d/sofa/wire_132192219-color.png"));
	sofa.getMesh(3)->setColorTexId(loadTex("../modelos_3d/sofa/Material__28-metallic.png"));
	sofa.getMesh(0)->setColorTexId(loadTex("../modelos_3d/sofa/wire_132192219-color.png"));

	luciernaga.getMesh(0)->setColorTexId(loadTex("../modelos_3d/luciernaga/colorCuerpo.png"));
	luciernaga.getMesh(1)->setColorTexId(loadTex("../modelos_3d/luciernaga/colorAlas.png"));

	objects.push_back(coraline);
	objects.push_back(suelo);
	objects.push_back(llave);
	objects.push_back(mesa);
	objects.push_back(luciernaga);
	objects.push_back(ojoAnillo);
	objects.push_back(silla);
	objects.push_back(ojoPalanca);
	objects.push_back(ojoEstrella);
	objects.push_back(mascara);
	objects.push_back(armario);
	objects.push_back(sofa);

	initPlane();
	initFBO();
	resizeFBO(SCREEN_SIZE);

	glutMainLoop();

	destroy();

	return 0;
}

//////////////////////////////////////////
// Funciones auxiliares
void initContext(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitContextVersion(3, 3);
	glutInitContextFlags(GLUT_FORWARD_COMPATIBLE);
	glutInitContextProfile(GLUT_CORE_PROFILE);
	//glutInitContextProfile(GLUT_COMPATIBILITY_PROFILE);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(SCREEN_SIZE);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("Prácticas GLSL");

	glewExperimental = GL_TRUE;
	GLenum err = glewInit();
	if (GLEW_OK != err)
	{
		std::cout << "Error: " << glewGetErrorString(err) << std::endl;
		exit(-1);
	}

	const GLubyte *oglVersion = glGetString(GL_VERSION);
	std::cout << "This system supports OpenGL Version: " << oglVersion << std::endl;

	//Dejar el mouse en el centro
	glutSetCursor(GLUT_CURSOR_NONE);

	glutReshapeFunc(resizeFunc);
	glutDisplayFunc(renderFunc);
	glutIdleFunc(idleFunc);
	glutKeyboardFunc(keyboardFunc);
	glutMouseFunc(mouseFunc);
	glutPassiveMotionFunc(mousePassMoveFunc);
}

void initOGL()
{
	glEnable(GL_DEPTH_TEST);
	glClearColor(0.2f, 0.2f, 0.2f, 0.0f);

	glFrontFace(GL_CCW);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glEnable(GL_CULL_FACE);

	nearPlane = 1.0;
	farPlane = 50.0;

	proj = glm::perspective(glm::radians(60.0f), 1.0f, nearPlane, farPlane);

	saturation = 0.6;
}


void destroy()
{
	glDetachShader(program, vshader);
	glDetachShader(program, fshader);
	glDeleteShader(vshader);
	glDeleteShader(fshader);
	glDeleteProgram(program);


	glDetachShader(postProccesProgram, postProccesVShader);
	glDetachShader(postProccesProgram, postProccesFShader);
	glDeleteShader(postProccesVShader);
	glDeleteShader(postProccesFShader);
	glDeleteProgram(postProccesProgram);

	glDetachShader(bloomProgram, bloomVShader);
	glDetachShader(bloomProgram, bloomFShader);
	glDeleteShader(bloomVShader);
	glDeleteShader(bloomFShader);
	glDeleteProgram(bloomProgram);

	if (inPos != -1) glDeleteBuffers(1, &posVBO);
	if (inColor != -1) glDeleteBuffers(1, &colorVBO);
	if (inNormal != -1) glDeleteBuffers(1, &normalVBO);
	if (inTexCoord != -1) glDeleteBuffers(1, &texCoordVBO);
	glDeleteBuffers(1, &triangleIndexVBO);

	glDeleteVertexArrays(1, &vao);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glDeleteBuffers(1, &planeVertexVBO);
	glBindVertexArray(0);
	glDeleteVertexArrays(1, &planeVAO);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glDeleteFramebuffers(1, &fbo);
	glDeleteTextures(1, &colorBuffTexId);
	glDeleteTextures(1, &brightBuffTexId);
	glDeleteTextures(1, &depthBuffTexId);

	glDeleteTextures(1, &colorTexId);
	glDeleteTextures(1, &emiTexId);

	glDeleteTextures(1, &vertexBuffTexId);
}

void initShaderFw(const char *vname, const char *fname)
{
	vshader = loadShader(vname, GL_VERTEX_SHADER);
	fshader = loadShader(fname, GL_FRAGMENT_SHADER);

	program = glCreateProgram();
	glAttachShader(program, vshader);
	glAttachShader(program, fshader);

	glBindAttribLocation(program, 0, "inPos");
	glBindAttribLocation(program, 1, "inColor");
	glBindAttribLocation(program, 2, "inNormal");
	glBindAttribLocation(program, 3, "inTexCoord");


	glLinkProgram(program);

	int linked;
	glGetProgramiv(program, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		//Calculamos una cadena de error
		GLint logLen;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLen);

		char *logString = new char[logLen];
		glGetProgramInfoLog(program, logLen, NULL, logString);
		std::cout << "Error: " << logString << std::endl;
		delete[] logString;

		glDeleteProgram(program);
		program = 0;
		exit(-1);
	}

	uNormalMat = glGetUniformLocation(program, "normal");
	uModelViewMat = glGetUniformLocation(program, "modelView");
	uModelViewProjMat = glGetUniformLocation(program, "modelViewProj");

	uColorTex = glGetUniformLocation(program, "colorTex");
	uEmiTex = glGetUniformLocation(program, "emiTex");


	inPos = glGetAttribLocation(program, "inPos");
	inColor = glGetAttribLocation(program, "inColor");
	inNormal = glGetAttribLocation(program, "inNormal");
	inTexCoord = glGetAttribLocation(program, "inTexCoord");
}

void initShaderPP(const char* vname, const char* fname)
{
	postProccesVShader = loadShader(vname, GL_VERTEX_SHADER);
	postProccesFShader = loadShader(fname, GL_FRAGMENT_SHADER);

	postProccesProgram = glCreateProgram();
	glAttachShader(postProccesProgram, postProccesVShader);
	glAttachShader(postProccesProgram, postProccesFShader);

	glBindAttribLocation(postProccesProgram, 0, "inPos");

	glLinkProgram(postProccesProgram);

	int linked;
	glGetProgramiv(postProccesProgram, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		//Calculamos una cadena de error
		GLint logLen;
		glGetProgramiv(postProccesProgram, GL_INFO_LOG_LENGTH, &logLen);
		char* logString = new char[logLen];
		glGetProgramInfoLog(postProccesProgram, logLen, NULL, logString);
		std::cout << "Error: " << logString << std::endl;
		delete logString;
		glDeleteProgram(postProccesProgram);
		postProccesProgram = 0;
		exit(-1);
	}

	uColorTexPP = glGetUniformLocation(postProccesProgram, "colorTex");
	inPosPP = glGetAttribLocation(postProccesProgram, "inPos");
	uDepthTexPP = glGetUniformLocation(postProccesProgram, "depthTex");
	uBrightTexPP = glGetUniformLocation(postProccesProgram, "brightTex");
	uBloomTexPP = glGetUniformLocation(postProccesProgram, "bloomTex");
	uSaturationPP = glGetUniformLocation(postProccesProgram, "saturationTex");
	uConvolutionMatrix = glGetUniformLocation(postProccesProgram, "convolutionMatrix");
	uMaskFactor = glGetUniformLocation(postProccesProgram, "maskFactor");
	uFocalDistance = glGetUniformLocation(postProccesProgram, "focalDistance");
	uMaxFactorDistance = glGetUniformLocation(postProccesProgram, "maxFactorDistance");
}

void initShaderSaturation(const char* vname, const char* fname)
{
	saturationVShader = loadShader(vname, GL_VERTEX_SHADER);
	saturationFShader = loadShader(fname, GL_FRAGMENT_SHADER);

	saturationProgram = glCreateProgram();
	glAttachShader(saturationProgram, saturationVShader);
	glAttachShader(saturationProgram, saturationFShader);

	glBindAttribLocation(saturationProgram, 0, "inPos");

	glLinkProgram(saturationProgram);

	int linked;
	glGetProgramiv(saturationProgram, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		//Calculamos una cadena de error
		GLint logLen;
		glGetProgramiv(saturationProgram, GL_INFO_LOG_LENGTH, &logLen);
		char* logString = new char[logLen];
		glGetProgramInfoLog(saturationProgram, logLen, NULL, logString);
		std::cout << "Error: " << logString << std::endl;
		delete logString;
		glDeleteProgram(saturationProgram);
		saturationProgram = 0;
		exit(-1);
	}

	uSaturationValue = glGetUniformLocation(saturationProgram, "saturation");
	uColorTexPP = glGetUniformLocation(saturationProgram, "colorTex");
	inPosPP = glGetAttribLocation(saturationProgram, "inPos");

}

void initShaderBloom(const char* vname, const char* fname)
{
	bloomVShader = loadShader(vname, GL_VERTEX_SHADER);
	bloomFShader = loadShader(fname, GL_FRAGMENT_SHADER);

	bloomProgram = glCreateProgram();
	glAttachShader(bloomProgram, bloomVShader);
	glAttachShader(bloomProgram, bloomFShader);

	glBindAttribLocation(bloomProgram, 0, "inPos");

	glLinkProgram(bloomProgram);

	int linked;
	glGetProgramiv(bloomProgram, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		//Calculamos una cadena de error
		GLint logLen;
		glGetProgramiv(bloomProgram, GL_INFO_LOG_LENGTH, &logLen);
		char* logString = new char[logLen];
		glGetProgramInfoLog(bloomProgram, logLen, NULL, logString);
		std::cout << "Error: " << logString << std::endl;
		delete logString;
		glDeleteProgram(bloomProgram);
		bloomProgram = 0;
		exit(-1);
	}


	inPosPP = glGetAttribLocation(bloomProgram, "inPos");
	uBrightTexPP = glGetUniformLocation(bloomProgram, "brightTex");

}

void initObj()
{
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	if (inPos != -1)
	{
		glGenBuffers(1, &posVBO);
		glBindBuffer(GL_ARRAY_BUFFER, posVBO);
		glBufferData(GL_ARRAY_BUFFER, cubeNVertex*sizeof(float) * 3,
			cubeVertexPos, GL_STATIC_DRAW);
		glVertexAttribPointer(inPos, 3, GL_FLOAT, GL_FALSE, 0, 0);
		glEnableVertexAttribArray(inPos);
	}

	if (inColor != -1)
	{
		glGenBuffers(1, &colorVBO);
		glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
		glBufferData(GL_ARRAY_BUFFER, cubeNVertex*sizeof(float) * 3,
			cubeVertexColor, GL_STATIC_DRAW);
		glVertexAttribPointer(inColor, 3, GL_FLOAT, GL_FALSE, 0, 0);
		glEnableVertexAttribArray(inColor);
	}

	if (inNormal != -1)
	{
		glGenBuffers(1, &normalVBO);
		glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
		glBufferData(GL_ARRAY_BUFFER, cubeNVertex*sizeof(float) * 3,
			cubeVertexNormal, GL_STATIC_DRAW);
		glVertexAttribPointer(inNormal, 3, GL_FLOAT, GL_FALSE, 0, 0);
		glEnableVertexAttribArray(inNormal);
	}


	if (inTexCoord != -1)
	{
		glGenBuffers(1, &texCoordVBO);
		glBindBuffer(GL_ARRAY_BUFFER, texCoordVBO);
		glBufferData(GL_ARRAY_BUFFER, cubeNVertex*sizeof(float) * 2,
			cubeVertexTexCoord, GL_STATIC_DRAW);
		glVertexAttribPointer(inTexCoord, 2, GL_FLOAT, GL_FALSE, 0, 0);
		glEnableVertexAttribArray(inTexCoord);
	}

	glGenBuffers(1, &triangleIndexVBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, triangleIndexVBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,
		cubeNTriangleIndex*sizeof(unsigned int) * 3, cubeTriangleIndex,
		GL_STATIC_DRAW);

	model = glm::mat4(1.0f);

	colorTexId = loadTex("../img/color2.png");
	emiTexId = loadTex("../img/emissive.png");
}

void initObj(Object obj)
{
	for (int i = 0; i < obj.numMeshes(); i++)
	{
		glGenVertexArrays(1, obj.getMesh(i)->getVaoDirection());
		glBindVertexArray(obj.getMesh(i)->getVao());



		if (inPos != -1)
		{
			glGenBuffers(1, obj.getMesh(i)->getPosVBODirection());
			glBindBuffer(GL_ARRAY_BUFFER, obj.getMesh(i)->getPosVBO());
			glBufferData(GL_ARRAY_BUFFER, obj.getNumVertex(i) * sizeof(float) * 3,
				obj.getVertexPos(i), GL_STATIC_DRAW);
			glVertexAttribPointer(inPos, 3, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(inPos);
		}
		if (inColor != -1)
		{
			glGenBuffers(1, obj.getMesh(i)->getColorVBODirection());
			glBindBuffer(GL_ARRAY_BUFFER, obj.getMesh(i)->getColorVBO());
			glBufferData(GL_ARRAY_BUFFER, obj.getNumVertex(i) * sizeof(float) * 3,
				obj.getVertexColor(i), GL_STATIC_DRAW);
			glVertexAttribPointer(inColor, 3, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(inColor);
		}

		if (inNormal != -1)
		{
			glGenBuffers(1, obj.getMesh(i)->getNormalVBODirection());
			glBindBuffer(GL_ARRAY_BUFFER, obj.getMesh(i)->getNormalVBO());
			glBufferData(GL_ARRAY_BUFFER, obj.getNumVertex(i) * sizeof(float) * 3,
				obj.getVertexNormal(i), GL_STATIC_DRAW);
			glVertexAttribPointer(inNormal, 3, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(inNormal);
		}
		if (inTexCoord != -1)
		{
			glGenBuffers(1, obj.getMesh(i)->getTexCoordVBODirection());
			glBindBuffer(GL_ARRAY_BUFFER, obj.getMesh(i)->getTexCoordVBO());
			glBufferData(GL_ARRAY_BUFFER, obj.getNumVertex(i) * sizeof(float) * 2,
				obj.getVertexTexCoord(i), GL_STATIC_DRAW);
			glVertexAttribPointer(inTexCoord, 2, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(inTexCoord);
		}

		glGenBuffers(1, obj.getMesh(i)->getTriangleIndexVBODirection());
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, obj.getMesh(i)->getTriangleIndexVBO());
		glBufferData(GL_ELEMENT_ARRAY_BUFFER,
			obj.getNumFaces(i) * sizeof(unsigned int) * 3, obj.getFaces(i),
			GL_STATIC_DRAW);



	}
}

void initPlane()
{
	glGenVertexArrays(1, &planeVAO);
	glBindVertexArray(planeVAO);

	glGenBuffers(1, &planeVertexVBO);
	glBindBuffer(GL_ARRAY_BUFFER, planeVertexVBO);
	glBufferData(GL_ARRAY_BUFFER, planeNVertex * sizeof(float) * 3,
		planeVertexPos, GL_STATIC_DRAW);
	glVertexAttribPointer(inPosPP, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(inPosPP);
}

void initFBO()
{
	glGenFramebuffers(1, &fbo);



	glGenTextures(1, &colorBuffTexId); //1 Texturas de color
	glGenTextures(1, &brightBuffTexId); //1 Texturas de color
	glGenTextures(1, &depthBuffTexId);

	glGenFramebuffers(2, &bloomFBO[0]); //Texturas para el bloom
	glGenTextures(2, &bloomTexId[0]);

	glGenFramebuffers(1, &saturationFBO);
	glGenTextures(1, &saturationTexId);

}

void resizeFBO(unsigned int w, unsigned int h)
{
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);

	glBindTexture(GL_TEXTURE_2D, colorBuffTexId);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0,
		GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);

	glBindTexture(GL_TEXTURE_2D, brightBuffTexId);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0,
		GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);

	glBindTexture(GL_TEXTURE_2D, depthBuffTexId);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, w, h, 0,
		GL_DEPTH_COMPONENT, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthBuffTexId, 0);



	glBindFramebuffer(GL_FRAMEBUFFER, fbo);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
		GL_TEXTURE_2D, colorBuffTexId, 0);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1,
		GL_TEXTURE_2D, brightBuffTexId, 0);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
		depthBuffTexId, 0);



	const GLenum buffs[2] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 };
	glDrawBuffers(2, buffs);

	if (GL_FRAMEBUFFER_COMPLETE != glCheckFramebufferStatus(GL_FRAMEBUFFER))
	{
		std::cerr << "Error configurando el FBO" << std::endl;
		exit(-1);
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);


	for (unsigned int i = 0; i < 2; i++)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, bloomFBO[i]);

		glBindTexture(GL_TEXTURE_2D, bloomTexId[i]);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, w, h, 0, GL_RGBA, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, bloomTexId[i], 0);



		if (GL_FRAMEBUFFER_COMPLETE != glCheckFramebufferStatus(GL_FRAMEBUFFER))
		{
			std::cerr << "Error configurando el bloom FBO" << std::endl;
			exit(-1);
		}
	}


	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glBindFramebuffer(GL_FRAMEBUFFER, saturationFBO);

	glBindTexture(GL_TEXTURE_2D, saturationTexId);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0,
		GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, saturationTexId, 0);

	if (GL_FRAMEBUFFER_COMPLETE != glCheckFramebufferStatus(GL_FRAMEBUFFER))
	{
		std::cerr << "Error configurando el saturation FBO" << std::endl;
		exit(-1);
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}



GLuint loadShader(const char *fileName, GLenum type)
{
	unsigned int fileLen;
	char *source = loadStringFromFile(fileName, fileLen);

	//////////////////////////////////////////////
	//Creación y compilación del Shader
	GLuint shader;
	shader = glCreateShader(type);
	glShaderSource(shader, 1,
		(const GLchar **)&source, (const GLint *)&fileLen);
	glCompileShader(shader);
	delete[] source;

	//Comprobamos que se compilo bien
	GLint compiled;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
	if (!compiled)
	{
		//Calculamos una cadena de error
		GLint logLen;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLen);

		char *logString = new char[logLen];
		glGetShaderInfoLog(shader, logLen, NULL, logString);
		std::cout << "Error: " << logString << std::endl;
		delete[] logString;

		glDeleteShader(shader);
		exit(-1);
	}

	return shader;
}

unsigned int loadTex(const char *fileName)
{
	unsigned char *map;
	unsigned int w, h;
	map = loadTexture(fileName, w, h);

	if (!map)
	{
		std::cout << "Error cargando el fichero: "
			<< fileName << std::endl;
		exit(-1);
	}

	unsigned int texId;
	glGenTextures(1, &texId);
	glBindTexture(GL_TEXTURE_2D, texId);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA,
		GL_UNSIGNED_BYTE, (GLvoid*)map);
	delete[] map;
	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
		GL_LINEAR_MIPMAP_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);

	return texId;
}

void renderFunc()
{
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);






	//Render Objeto
	for (int i = 0; i < objects.size(); i++)
	{

		if (i != 4)
		{
			for (int idx = 0; idx < objects[i].numMeshes(); idx++)
			{
				renderObj(objects[i].getMesh(idx), objects[i].getModelMatrix());
			}
		}
		else if (i == 4)
		{
			renderParticles();
		}

	}

	glDisable(GL_CULL_FACE);
	glDisable(GL_DEPTH_TEST);

	//Código pasadas de bloom

	glBindFramebuffer(GL_FRAMEBUFFER, bloomFBO[0]);

	glUseProgram(bloomProgram);


	bool buffIdx = false;
	bool firstIteration = true;

	for (unsigned int i = 0; i < 10; i++)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, bloomFBO[buffIdx]);


		if (firstIteration && uBrightTexPP != -1)
		{
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, brightBuffTexId);
			glUniform1i(uBrightTexPP, 0);
		}

		if (!firstIteration && uBrightTexPP != -1)
		{
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, bloomTexId[buffIdx]);
			glUniform1i(uBrightTexPP, 0);
		}

		glBindTexture(GL_TEXTURE_2D, firstIteration ? brightBuffTexId: bloomTexId[buffIdx]);

		glBindVertexArray(planeVAO);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		if (firstIteration) firstIteration = false;
	}

	//Shader para la saturación
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glBindFramebuffer(GL_FRAMEBUFFER, saturationFBO);

	glUseProgram(saturationProgram);

	glUniform1f(uSaturationValue, saturation);

	if (uColorTexPP != -1)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, colorBuffTexId);
		glUniform1i(uColorTexPP, 0);
	}



	glBindVertexArray(planeVAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);


	//Post proceso final

	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glEnable(GL_BLEND);
	glBlendFunc(GL_CONSTANT_COLOR, GL_CONSTANT_ALPHA);
	glBlendColor(motionBlurFactor, motionBlurFactor, motionBlurFactor, 0.5f);		glBlendEquation(GL_FUNC_ADD);



	glUseProgram(postProccesProgram);

	if (uColorTexPP != -1)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, colorBuffTexId);
		glUniform1i(uColorTexPP, 0);
	}


	if (uBloomTexPP != -1)
	{
		glActiveTexture(GL_TEXTURE0 + 1);
		glBindTexture(GL_TEXTURE_2D, bloomTexId[0]);
		glUniform1i(uBloomTexPP, 1);
	}

	if (uDepthTexPP != -1)
	{
		glActiveTexture(GL_TEXTURE0 + 2);
		glBindTexture(GL_TEXTURE_2D, depthBuffTexId);
		glUniform1i(uDepthTexPP, 2);
	}

	if (uSaturationPP != -1)
	{
		glActiveTexture(GL_TEXTURE0 + 3);
		glBindTexture(GL_TEXTURE_2D, saturationTexId);
		glUniform1i(uSaturationPP, 3);
	}

	if (uConvolutionMatrix != -1) glUniform1fv(uConvolutionMatrix, 25, &(GLfloat)convolutionMatrix[0]);

	if (uMaskFactor != -1) glUniform1f(uMaskFactor, maskFactor);

	if (uMaxFactorDistance != -1) glUniform1f(uMaxFactorDistance, maxFactorDistance);

	if (uFocalDistance != -1) glUniform1f(uFocalDistance, focalDistance);


	glBindVertexArray(planeVAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glDisable(GL_BLEND);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	glUseProgram(NULL);
	//EN EL MAIN.CPP HAY UN ERROR AQUI, QUITAR LOS DISABLE DE ABAJO

	glutSwapBuffers();
}

void renderObj(Mesh* mesh, glm::mat4 model)
{


	glUseProgram(program);
	//-> pintado del objeto!!!!


	glm::mat4 modelView = camera.getMat() * model;
	glm::mat4 modelViewProj = proj * camera.getMat() * model;
	glm::mat4 normal = glm::transpose(glm::inverse(modelView));

	if (uModelViewMat != -1)
		glUniformMatrix4fv(uModelViewMat, 1, GL_FALSE,
			&(modelView[0][0]));
	if (uModelViewProjMat != -1)
		glUniformMatrix4fv(uModelViewProjMat, 1, GL_FALSE,
			&(modelViewProj[0][0]));
	if (uNormalMat != -1)
		glUniformMatrix4fv(uNormalMat, 1, GL_FALSE,
			&(normal[0][0]));
	//Texturas
	if (uColorTex != -1)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mesh->getColorTexId());
		glUniform1i(uColorTex, 0);
	}
	if (uEmiTex != -1)
	{
		glActiveTexture(GL_TEXTURE0 + 1);
		glBindTexture(GL_TEXTURE_2D, emiTexId);
		glUniform1i(uEmiTex, 1);
	}

	glBindVertexArray(mesh->getVao());
	glDrawElements(GL_TRIANGLES, mesh->getNumFaces() * 3,
		GL_UNSIGNED_INT, (void*)0);

	glUseProgram(NULL);

}

void renderCube()
{
	glm::mat4 modelView = camera.getMat() * model;
	glm::mat4 modelViewProj = proj * camera.getMat() * model;
	glm::mat4 normal = glm::transpose(glm::inverse(modelView));

	if (uModelViewMat != -1)
		glUniformMatrix4fv(uModelViewMat, 1, GL_FALSE,
		&(modelView[0][0]));
	if (uModelViewProjMat != -1)
		glUniformMatrix4fv(uModelViewProjMat, 1, GL_FALSE,
		&(modelViewProj[0][0]));
	if (uNormalMat != -1)
		glUniformMatrix4fv(uNormalMat, 1, GL_FALSE,
		&(normal[0][0]));

	glBindVertexArray(vao);
	glDrawElements(GL_TRIANGLES, cubeNTriangleIndex * 3,
		GL_UNSIGNED_INT, (void*)0);
}



void resizeFunc(int width, int height)
{
	glViewport(0, 0, width, height);
	proj = glm::perspective(glm::radians(60.0f), float(width) /float(height), 1.0f, 50.0f);

	resizeFBO(width, height);

	glutPostRedisplay();
}

void idleFunc()
{
	angle = (angle > 3.141592f * 2.0f) ? 0 : angle + 0.02f;

	static float lastTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
	float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
	float deltaTime = currentTime - lastTime;
	lastTime = currentTime;

	timeCounter += deltaTime;

	spawnParticles(deltaTime);
	updateParticles(deltaTime);



	glutPostRedisplay();
}

void keyboardFunc(unsigned char key, int x, int y)
{
	//Movimiento cámara
	if (key == 'w' || key == 's')
		camera.moveCameraZ(key);
	else if (key == 'a' || key == 'd')
		camera.moveCameraX(key);
	else if (key == 'q' || key == 'e')
		camera.moveCameraY(key);

	if (key == 'm') //Saturación alta
		saturation = 1.7;

	if (key == 'n') //Saturación baja
		saturation = 0.6;

	switch (key) {

	case '+':
		motionBlurFactor = std::min(1.0f, motionBlurFactor + 0.1f);
		std::cout << "Motion Blur Factor: " << motionBlurFactor << std::endl; //Blending negro
		break;
	case '-':
		motionBlurFactor = std::max(.0f, motionBlurFactor - 0.1f);
		std::cout << "Motion Blur Factor: " << motionBlurFactor << std::endl; //Blending blanco
		break;
	case 'i':
		focalDistance += 0.5f;
		std::cout << "Focal Distance: " << focalDistance << std::endl;  //Sumar al Focal distance
		break;
	case 'k':
		focalDistance = std::max(0.0f, focalDistance - 0.5f);
		std::cout << "Focal Distance: " << focalDistance << std::endl; //restar al Focal distance
		break;

	case 'l':
		maxFactorDistance += 0.1;
		std::cout << "Max Blur Distance: " << maxFactorDistance << std::endl;  //Sumar al max factor distance
		break;

	case 'j':
		maxFactorDistance = std::max(0.0f, maxFactorDistance - 0.1f);
		std::cout << "Max Blur Distance: " << maxFactorDistance << std::endl;  //Restar al max factor distance
		break;

		//Acceso a diferentes máscaras de convolución

	case '1':
		maskFactor = maskFactorCalc(v1);
		std::copy(std::begin(v1), std::end(v1), std::begin(convolutionMatrix));
		std::cout << "La máscara activa actual es la 1" << std::endl;
		break;
	case '2':
		maskFactor = maskFactorCalc(v2);
		std::copy(std::begin(v2), std::end(v2), std::begin(convolutionMatrix));
		std::cout << "La máscara activa actual es la 2" << std::endl;
		break;
	case '3':
		maskFactor = maskFactorCalc(v3);
		std::copy(std::begin(v3), std::end(v3), std::begin(convolutionMatrix));
		std::cout << "La máscara activa actual es la 3" << std::endl;
		break;
	case '4':
		maskFactor = maskFactorCalc(v4);
		std::copy(std::begin(v4), std::end(v4), std::begin(convolutionMatrix));
		std::cout << "La máscara activa actual es la 4" << std::endl;
		break;
	case '5':
		maskFactor = maskFactorCalc(v5);
		std::copy(std::begin(v5), std::end(v5), std::begin(convolutionMatrix));
		std::cout << "La máscara activa actual es la 5" << std::endl;
		break;

	case '0':
		maskFactor = maskFactorCalc(v0);
		std::copy(std::begin(v0), std::end(v0), std::begin(convolutionMatrix));
		std::cout << "La máscara activa actual es la 0 (original)" << std::endl;
		break;

	default:
		break;
	}

}
void mouseFunc(int button, int state, int x, int y){}

void mousePassMoveFunc(int x, int y)
{
	camera.moveMouse(x, y);
	std::cout << "Pasivo en la posición " << x << " " << y << std::endl << std::endl;
	glutWarpPointer(glutGet(GLUT_INIT_WINDOW_WIDTH) / 2, glutGet(GLUT_INIT_WINDOW_HEIGHT) / 2);
}

bool DoTheImportThing(const std::string& pFile, Object& obj)
{
	// Create an instance of the Importer class
	Assimp::Importer importer;
	sc = importer.ReadFile(pFile,
		aiProcess_CalcTangentSpace |
		aiProcess_Triangulate |
		aiProcess_JoinIdenticalVertices |
		aiProcess_SortByPType);
	// If the import failed, report it
	if (!sc) {
		//DoTheErrorLogging(importer.GetErrorString());
		return false;
		std::cout << "Objeto no encontrado" << std::endl;
	}

	for (unsigned int n = 0; n < sc->mNumMeshes; ++n)
	{
		const aiMesh* mesh = sc->mMeshes[n];

		unsigned int* faceArray;
		faceArray = (unsigned int*)malloc(sizeof(unsigned int) * mesh->mNumFaces * 3);
		unsigned int faceIndex = 0;
		float* vertexArray;
		unsigned int vertexIndex = 0;
		float* normalArray;
		unsigned int normalIndex = 0;
		float* textCoordsArray;

		if (mesh->HasFaces()) {//por defecto siempre tiene, pero no está demás chequear
			for (unsigned int t = 0; t < mesh->mNumFaces; ++t) {
				const aiFace* face = &mesh->mFaces[t];
				memcpy(&faceArray[faceIndex], face->mIndices, 3 * sizeof(unsigned int));
				faceIndex += 3;
			}
		}
		if (mesh->HasPositions()) { //Idem: por defecto siempre tiene.
			vertexArray = (float*)malloc(sizeof(float) * mesh->mNumVertices * 3);
			for (unsigned int k = 0; k < mesh->mNumVertices; ++k) {
				const aiVector3D* vertex = &mesh->mVertices[k];
				memcpy(&vertexArray[vertexIndex], &float(vertex->x), sizeof(float));
				memcpy(&vertexArray[vertexIndex + 1], &float(vertex->y), sizeof(float));
				memcpy(&vertexArray[vertexIndex + 2], &float(vertex->z), sizeof(float));
				vertexIndex += 3;
			}
		}
		if (mesh->HasNormals()) {
			normalArray = (float*)malloc(sizeof(float) * mesh->mNumVertices * 3);
			for (unsigned int k = 0; k < mesh->mNumVertices; ++k) {
				const aiVector3D* a_normal = &mesh->mNormals[k];
				memcpy(&normalArray[normalIndex], &float(a_normal->x), sizeof(float));
				memcpy(&normalArray[normalIndex + 1], &float(a_normal->y), sizeof(float));
				memcpy(&normalArray[normalIndex + 2], &float(a_normal->z), sizeof(float));
				normalIndex += 3;
			}
		}
		if (mesh->mTextureCoords != NULL) {
			textCoordsArray = (float*)malloc(sizeof(float) * 2 * mesh->mNumVertices);
			for (unsigned int k = 0; k < mesh->mNumVertices; ++k) {
				const aiVector3D* a_textCoord = &mesh->mTextureCoords[0][k];
				memcpy(&textCoordsArray[k * 2], &float(a_textCoord->x), sizeof(float));
				memcpy(&textCoordsArray[k * 2 + 1], &float(a_textCoord->y), sizeof(float));
			}
		}

		obj.pushMesh(new Mesh(mesh->mNumVertices, mesh->mNumFaces, vertexArray, faceArray, 0, normalArray, textCoordsArray));


	}
	return true;
}

void spawnParticles(float deltaTime) {
	static float timeAccumulator = 0.0f;
	timeAccumulator += deltaTime;

	int newParticles = static_cast<int>(particleSpawnRate * timeAccumulator);
	timeAccumulator -= newParticles / particleSpawnRate;



	for (int i = 0; i < newParticles; ++i) {
		Particle newParticle;
		newParticle.setParticlePosition(emitterPosition);

		newParticle.setParticleVelocity(glm::vec3(
			(rand() % 100 - 50) / 500.0f,
			(rand() % 100 - 50) / 500.0f,
			(rand() % 100 - 50) / 500.0f
		));



		newParticle.setParticleLife(maxParticleLifeTime * 2.0f);

		particles.push_back(newParticle);
	}
}

void updateParticles(float deltaTime) {
	for (auto& p : particles) {
		if (p.getParticleLife() > 0.0f) {
			p.setParticleLife(p.getParticleLife() - deltaTime);

			glm::vec3 position = p.getParticlePosition();
			float life = p.getParticleLife();

			float radius = 2.0f;
			float angle = glm::radians(360.0f * (maxParticleLifeTime - life) / maxParticleLifeTime);
			position.x += radius * cos(angle) * deltaTime * 0.5f;
			position.z += radius * sin(angle) * deltaTime * 0.5f;

			float oscillationHeight = 0.5f;
			position.y += oscillationHeight * sin(2.0f * angle) * deltaTime;

			position += glm::vec3(
				(rand() % 100 - 50) / 10000.0f,
				(rand() % 100 - 50) / 10000.0f,
				(rand() % 100 - 50) / 10000.0f
			);

			p.setParticlePosition(position);
		}
	}

	particles.erase(
		std::remove_if(particles.begin(), particles.end(), [](const Particle& p) {return p.getParticleLife() <= 0.0f; }),
		particles.end()
	);
}

void renderParticles() {



	for (const auto& p : particles) {
		if (p.getParticleLife() > 0.0f) {
			glm::mat4 modelInstance = glm::mat4(1.0f);

			modelInstance = glm::translate(modelInstance, p.getParticlePosition());

			modelInstance = glm::scale(modelInstance, glm::vec3(0.001f));


			renderObj(luciernaga.getMesh(0), modelInstance);


			renderObj(luciernaga.getMesh(1), modelInstance);
		}
	}
}