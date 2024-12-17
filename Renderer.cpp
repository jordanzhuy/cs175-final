#include "Renderer.h"
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

static bool first = true;
Renderer::Renderer() {
    myShaderManager = new ShaderManager();
}

Renderer::~Renderer(){
    delete myShaderManager;
}

void Renderer::iterationStep(ParticleSystem* particleSystem) {
    particleSystem->updateSorted();

    // set data to ssbo
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Particle) * particleSystem->n_particle, particleSystem->particles.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, blockMapSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(glm::uvec2) * particleSystem->blockRangeMap.size(), particleSystem->blockRangeMap.data(), GL_DYNAMIC_DRAW);
    
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

    // bind buffer bases
    ShaderProgram* computeSim = myShaderManager->getShaderProgram("computeSim");
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, particleSSBO); // bind to 0
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, blockMapSSBO); // bind to 1

    // compute shader execution
    glUseProgram(computeSim->programID);
    glUniform1iv(glGetUniformLocation(computeSim->programID, "neightborOffset"), 27, particleSystem->neighborOffset.data());
    glUniform1i(glGetUniformLocation(computeSim->programID, "particleCount"), particleSystem->n_particle);
    glUniform1i(glGetUniformLocation(computeSim->programID, "blockCount"), particleSystem->blockRangeMap.size());
    glUniform3fv(glGetUniformLocation(computeSim->programID, "boundLow"), 1, glm::value_ptr(particleSystem->boundLow));
    glUniform3fv(glGetUniformLocation(computeSim->programID, "boundHigh"), 1, glm::value_ptr(particleSystem->boundHigh));
    glUniform3uiv(glGetUniformLocation(computeSim->programID, "blockSize"), 1, glm::value_ptr(particleSystem->blockSize));

    // pass 1: calculate density and pressure
    glUniform1i(glGetUniformLocation(computeSim->programID, "passNum"), 0);
    glDispatchCompute(particleSystem->n_particle / 256 + 1, 1, 1); // Launch enough workgroups for all particles
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

    // pass 2: calculate v and a
    glUniform1i(glGetUniformLocation(computeSim->programID, "passNum"), 1);
    glDispatchCompute(particleSystem->n_particle / 256 + 1, 1, 1); // Launch enough workgroups for all particles
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

    //if ("density: %f\n", particleSystem->particles[50].density > 1000.01){
    //    printf("density: %f\n", particleSystem->particles[50].density);
    //}
    //printf("position: %f, %f, %f\n", particleSystem->particles[10].position.x, particleSystem->particles[10].position.y, particleSystem->particles[10].position.z);
    //printf("density: %f\n", particleSystem->particles[10].density);
    //printf("pressure: %f\n", particleSystem->particles[10].pressure);
    //printf("neighborCount: %d\n", particleSystem->particles[10].neightborCount);


    // retrieve particle data back
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleSSBO);
    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, particleSystem->n_particle * sizeof(Particle), (void*)particleSystem->particles.data());
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    //if ( true){
    //    printf("%d\n", particleSystem->particles[204].neightborCount);
//
    //}
    
    

}

void Renderer::renderParticles(glm::mat4 viewMatrix, glm::mat4 perspectiveMatrix, ParticleSystem* particleSystem) {
    glClearColor(0.3f, 0.3f, 0.3f, 1.0f);

    for (int i = 0; i < iterationPerFrame; i++) {
        iterationStep(particleSystem);
    }

    glFinish();

   

    ShaderProgram* fluidSim = myShaderManager->getShaderProgram("fluidSim");
    // Render particles using vert and frag
	glUseProgram(fluidSim->programID);
    glUniformMatrix4fv(glGetUniformLocation(fluidSim->programID, "modelMatrix"), 1, false, 
        glm::value_ptr(glm::translate(glm::mat4(1), glm::vec3(-CONTAINER_X/2, 0, -CONTAINER_Z/2))));
	glUniformMatrix4fv(glGetUniformLocation(fluidSim->programID, "viewMatrix"), 1, false, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(fluidSim->programID, "projectionMatrix"), 1, false, glm::value_ptr(perspectiveMatrix));
	glBindVertexArray(particleVAO);
    
	glDrawArrays(GL_POINTS, 0, particleSystem->n_particle);
    glBindVertexArray(0);
}

void Renderer::initialize(ParticleSystem* particleSystem) {
    glEnable(GL_PROGRAM_POINT_SIZE);
    // glDisable(GL_DEPTH_TEST);
    //gen ssbo
    glGenBuffers(1, &particleSSBO);
    glGenBuffers(1, &blockMapSSBO);

	// set up vao
    glGenVertexArrays(1, &particleVAO);
    glBindVertexArray(particleVAO);

    // link vao
    glBindBuffer(GL_ARRAY_BUFFER, particleSSBO);
	GLint position_attribute = glGetAttribLocation(myShaderManager->getShaderProgram("fluidSim")->programID, "myPosition");
    GLint density_attribute = glGetAttribLocation(myShaderManager->getShaderProgram("fluidSim")->programID, "myDensity");
    GLint neighbor_attribute = glGetAttribLocation(myShaderManager->getShaderProgram("fluidSim")->programID, "neighborCount");
    glVertexAttribPointer(position_attribute, 3, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, position));
    glEnableVertexAttribArray(position_attribute);

    //glVertexAttribPointer(density_attribute, 1, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, density));
    //glEnableVertexAttribArray(density_attribute);

    //glVertexAttribPointer(neighbor_attribute, 1, GL_INT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, neightborCount));
    //glEnableVertexAttribArray(neighbor_attribute);

    glBindVertexArray(0);
    
}

void Renderer::loadShaders() {
    myShaderManager->resetShaders();
	myShaderManager->addFluidShaderProgram();
    myShaderManager->addComputeShaderProgram();
}