#include "Renderer.h"
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

static bool first = true;
Renderer::Renderer() {
    eyePosition = glm::vec3(0.65, 0.85, 0.43);
    int drawNormal = 0;
    int pause = 0;
    myShaderManager = new ShaderManager();
}

Renderer::~Renderer(){
    delete myShaderManager;
}

void Renderer::iterationStep(ParticleSystem* particleSystem) {



    // bind buffer bases
    ShaderProgram* computeSim = myShaderManager->getShaderProgram("computeSim");
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, particleSSBO); // bind to 0

    // compute shader execution
    glUseProgram(computeSim->programID);
    glUniform1i(glGetUniformLocation(computeSim->programID, "particleCount"), particleSystem->n_particle);
    glUniform3fv(glGetUniformLocation(computeSim->programID, "boundLow"), 1, glm::value_ptr(particleSystem->boundLow));
    glUniform3fv(glGetUniformLocation(computeSim->programID, "boundHigh"), 1, glm::value_ptr(particleSystem->boundHigh));
    glUniform1f(glGetUniformLocation(computeSim->programID, "viscosityExp"), particleSystem->viscosityExp);
    // pass 2: calculate v and a
    glUniform1i(glGetUniformLocation(computeSim->programID, "passNum"), 0);
    glDispatchCompute(particleSystem->n_particle / 256 + 1, 1, 1); // Launch enough workgroups for all particles
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT | GL_VERTEX_ATTRIB_ARRAY_BARRIER_BIT);

    // pass 3
    glUniform1i(glGetUniformLocation(computeSim->programID, "passNum"), 1);
    glDispatchCompute(particleSystem->n_particle / 256 + 1, 1, 1); // Launch enough workgroups for all particles
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT | GL_VERTEX_ATTRIB_ARRAY_BARRIER_BIT);

    //if ("density: %f\n", particleSystem->particles[50].density > 1000.01){
    //    printf("density: %f\n", particleSystem->particles[50].density);
    //}
    //printf("position: %f, %f, %f\n", particleSystem->particles[10].position.x, particleSystem->particles[10].position.y, particleSystem->particles[10].position.z);
    //printf("density: %f\n", particleSystem->particles[10].density);
    //printf("pressure: %f\n", particleSystem->particles[10].pressure);
    // printf("neighborCount: %d\n", particleSystem->particles[10].neighborCount);

    //if ( true){
    //    printf("%d\n", particleSystem->particles[204].neightborCount);
//
    //}
    
    

}

void Renderer::renderParticles(glm::mat4 perspectiveMatrix, ParticleSystem* particleSystem) {
    glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
    
    if (!pause){
        for (int i = 0; i < iterationPerFrame; i++) {
            iterationStep(particleSystem);
        }
    }
    
    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_POINT_SPRITE);

    glFinish();

   
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    ShaderProgram* fluidSim = myShaderManager->getShaderProgram("fluidSim");
    // Render particles using vert and frag
	glUseProgram(fluidSim->programID);
    glUniformMatrix4fv(glGetUniformLocation(fluidSim->programID, "modelMatrix"), 1, false, 
        glm::value_ptr(glm::translate(glm::scale(glm::mat4(1), glm::vec3(2,2,2)), glm::vec3(-CONTAINER_X/2, 0, -CONTAINER_Z/2))));
	glUniformMatrix4fv(glGetUniformLocation(fluidSim->programID, "viewMatrix"), 1, false, glm::value_ptr(glm::lookAt(eyePosition, lookAtPoint, upVec)));
	glUniformMatrix4fv(glGetUniformLocation(fluidSim->programID, "projectionMatrix"), 1, false, glm::value_ptr(perspectiveMatrix));
    glUniform3fv(glGetUniformLocation(fluidSim->programID, "lightPos"), 1, glm::value_ptr(glm::vec3(2,2,2)));
    glUniform3fv(glGetUniformLocation(fluidSim->programID, "eyePos"), 1, glm::value_ptr(eyePosition));
    glUniform1i(glGetUniformLocation(fluidSim->programID, "drawNormal"), drawNormal);
    glBindVertexArray(particleVAO);
    
	glDrawArrays(GL_POINTS, 0, particleSystem->n_particle);
    glBindVertexArray(0);
}

void Renderer::initialize(ParticleSystem* particleSystem) {
    
    // glDisable(GL_DEPTH_TEST);
    //gen ssbo
    glGenBuffers(1, &particleSSBO);

    // set data to ssbo
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Particle) * particleSystem->n_particle, particleSystem->particles.data(), GL_DYNAMIC_DRAW);
    
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	// set up vao
    glGenVertexArrays(1, &particleVAO);
    glBindVertexArray(particleVAO);

    // link vao
    glBindBuffer(GL_ARRAY_BUFFER, particleSSBO);
	GLint position_attribute = glGetAttribLocation(myShaderManager->getShaderProgram("fluidSim")->programID, "myPosition");
    GLint colorField_attribute = glGetAttribLocation(myShaderManager->getShaderProgram("fluidSim")->programID, "myColorField");
    GLint neighborCount_attribute = glGetAttribLocation(myShaderManager->getShaderProgram("fluidSim")->programID, "myNeighborCount");
    glVertexAttribPointer(position_attribute, 3, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, position));
    glEnableVertexAttribArray(position_attribute);

    glVertexAttribPointer(colorField_attribute, 3, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, colorField));
    glEnableVertexAttribArray(colorField_attribute);

    glVertexAttribPointer(neighborCount_attribute, 1, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, neighborCount));
    glEnableVertexAttribArray(neighborCount_attribute);

    glBindVertexArray(0);
    
}

void Renderer::resetParticles(ParticleSystem* particleSystem){
    particleSystem->particles.clear();
	particleSystem->initParticles(glm::vec3(0.01, 0.02, 0.01), glm::vec3(0.19, 0.18, 0.19), glm::vec3(0.006, 0.008, 0.006));
    // set data to ssbo
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleSSBO);
    glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(Particle) * particleSystem->n_particle, particleSystem->particles.data());
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

}
void Renderer::loadShaders() {
    myShaderManager->resetShaders();
	myShaderManager->addFluidShaderProgram();
    myShaderManager->addComputeShaderProgram();
}