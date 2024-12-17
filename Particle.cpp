#include "Particle.h"
#include <bits/stdc++.h>

ParticleSystem::ParticleSystem() {
    initParticles(glm::vec3(0.01, 0.02, 0.01), glm::vec3(0.19, 0.18, 0.19), glm::vec3(0.006, 0.008, 0.006));
};

ParticleSystem::~ParticleSystem() {
    particles.clear();
};

void ParticleSystem::initParticles(glm::vec3 origin, glm::vec3 end, glm::vec3 interval) {
    srand(42);
    float randmax = static_cast<float>(RAND_MAX);
    glm::uvec3 counts = glm::uvec3((end.x - origin.x)/interval.x, (end.y - origin.y)/interval.y, (end.z - origin.z)/interval.z);
    //printf("%d, %d, %d\n", counts.x, counts.y, counts.z);
    n_particle += counts.x * counts.y * counts.z;
    int count = 0;
    for (int x = 0; x < counts.x; x++){
        for (int y = 0; y < counts.y; y++){
            for (int z = 0; z < counts.z; z++){
                Particle p = Particle();
                float xrand = static_cast<float>(rand())/ randmax, 
                yrand = static_cast<float>(rand())/ randmax,  
                zrand = static_cast<float>(rand())/ randmax;
                
                p.position = origin + glm::vec3(((float)x+xrand) * interval.x, ((float)y+yrand) * interval.y, ((float)z+zrand) * interval.z);
                p.velocity = glm::vec3(0.0f, 0.0f, -0.03f);
                particles.push_back(p);
                count ++;
            }
        }
    }
    printf("nparticle: %d\n", n_particle);
}

