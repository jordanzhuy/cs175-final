#ifndef RENDERER_H
#define RENDERER_H

#include "ShaderManager.h"
#include "Particle.h"
#include <glm/glm.hpp>
#include <GL/glew.h>

class Renderer {
public:
    Renderer();
    ~Renderer();
    ShaderManager* myShaderManager;
    GLuint particleSSBO, particleVBO, particleVAO;
    GLuint particleShaderProgram;
    void renderParticles(glm::mat4 perspectiveMatrix, ParticleSystem* particleSystem);
    void initialize(ParticleSystem* particleSystem);
    void iterationStep(ParticleSystem* ParticleSystem);
    void resetParticles(ParticleSystem* ParticleSystem);
    void loadShaders();
    glm::vec3 eyePosition;
    glm::vec3 lookAtPoint = glm::vec3(0,0,0);
    glm::vec3 upVec = glm::vec3(0,1,0);
    glm::vec3 lightPos = glm::vec3(1.0f, 3.0f, 1.0f);
    int iterationPerFrame = 8;
    int drawNormal = 0;
    int pause = 0;
};

#endif
