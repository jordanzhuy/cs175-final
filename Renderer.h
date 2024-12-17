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
    GLuint blockMapSSBO;
    GLuint particleShaderProgram;
    void renderParticles(glm::mat4 viewMatrix, glm::mat4 perspectiveMatrix, ParticleSystem* particleSystem);
    void initialize(ParticleSystem* particleSystem);
    void iterationStep(ParticleSystem* ParticleSystem);
    void loadShaders();
    
    int iterationPerFrame = 16;
};

#endif
