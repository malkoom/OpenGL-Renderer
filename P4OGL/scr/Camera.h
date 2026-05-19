#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <IGL/IGlib.h>
class Camera
{
private:

	float yaw;
	float pitch;
	bool firstMouse;
	int lastX;
	int lastY;

	glm::vec3 cameraPos;

	glm::vec3 cameraDir; //Hacia donde apunta la camara (en realidad al revés)


	glm::vec3 cameraUp;

	glm::mat4 view;

public:
	Camera();
	void moveMouse(int x, int y);
	void updateCamera();
	void moveCameraX(unsigned char key);
	void moveCameraY(unsigned char key);
	void moveCameraZ(unsigned char key);
	
	glm::mat4 getMat();

};

