#include "Camera.h"
#include <iostream>
#include <gl/glew.h>
#define SOLVE_FGLUT_WARNING
#include <gl/freeglut.h> 

Camera::Camera()
{
	yaw = -90;
	pitch = 0;
	firstMouse = true;
	lastY = 0;
	lastX = 0;

	cameraPos = glm::vec3(0.0, 4, 6.0);
	cameraDir = glm::vec3(0, 0, -1); //Hacia donde apunta la camara 
	cameraUp = glm::vec3(0.0, 1.0, 0.0);
	view = glm::mat4(1.0);
	this->updateCamera();
}


void Camera::updateCamera()
{
	view = glm::lookAt(
		cameraPos,
		cameraDir + cameraPos,
		cameraUp
	);
}

void Camera::moveCameraX(unsigned char key)
{
	float speed = 0.1f;

	if (key == 'd')
	{
		cameraPos += glm::normalize(glm::cross(cameraDir, cameraUp)) * speed;
	}
	else if (key == 'a')
	{
		cameraPos -= glm::normalize(glm::cross(cameraDir, cameraUp)) * speed;
	}
	std::cout << cameraPos.x;
	updateCamera();

}

void Camera::moveCameraY(unsigned char key)
{
	float speed = 0.1f;

	if (key == 'q')
	{
		cameraPos -= cameraUp * speed;
	}
	else if (key == 'e')
	{
		cameraPos += cameraUp * speed;
	}
	std::cout << cameraPos.y;
	updateCamera();

}

void Camera::moveCameraZ(unsigned char key)
{

	float speed = 0.1f;

	if (key == 'w')
	{
		cameraPos += cameraDir * speed;
	}
	else if (key == 's')
	{
		cameraPos -= cameraDir * speed;
	}

	updateCamera();

}



void Camera::moveMouse(int x, int y)
{

	if (firstMouse)
	{
		lastX = x;
		lastY = y;
		firstMouse = false;
	}

	float xoffset = x - glutGet(GLUT_INIT_WINDOW_WIDTH)/2;
	float yoffset = glutGet(GLUT_INIT_WINDOW_HEIGHT) / 2 - y;
	lastX = x;
	lastY = y;

	float sensitivity = 0.1f;
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += xoffset;
	pitch += yoffset;



	if (pitch > 89.0f)
		pitch = 89.0f;
	if (pitch < -89.0f)
		pitch = -89.0f;

	glm::vec3 direction;
	direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	direction.y = sin(glm::radians(pitch));
	direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	cameraDir = glm::normalize(direction);

	this->updateCamera();

}

glm::mat4 Camera::getMat()
{
	return view;
}