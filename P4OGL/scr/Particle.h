#pragma once
#include <iostream>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Object.h"
class Particle : public Object
{
private:
	glm::vec3 position;
	glm::vec3 velocity;
	float life;
public:
	Particle(): life(1.0f), velocity(glm::vec3(1.0f)), position(glm::vec3(0.0f, 3.0f, 3.0f)){}
	Particle(float lifeToSet, glm::vec3 velocityToSet, glm::vec3 positionToSet) : life(lifeToSet), velocity(velocityToSet), position(positionToSet) {};
	glm::vec3 getParticlePosition() const { return this->position; }
	glm::vec3 getParticleVelocity() const { return this->velocity; }
	float getParticleLife() const { return this->life; }

	void setParticleLife(float lifeToSet) { this->life = lifeToSet; }
	void setParticleVelocity(glm::vec3 velocityToSet) { this->velocity = velocityToSet; }
	void setParticlePosition(glm::vec3 positionToSet) { this->position = positionToSet; }
};

