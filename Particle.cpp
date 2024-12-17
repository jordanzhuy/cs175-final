#include "Particle.h"
#include <bits/stdc++.h>

ParticleSystem::ParticleSystem() {
    for (int k = -1; k <= 1; k++) {
        for (int j = -1; j <= 1; j++) {
            for (int i = -1; i <= 1; i++) {
                neighborOffset.push_back(k * blockSize.x * blockSize.y + j * blockSize.x + i);
            }
        }
    }
    initParticles(glm::vec3(0.3, 0.2, 0.3), glm::vec3(0.5, 0.3, 0.5), glm::vec3(0.01, 0.01, 0.01));
};

ParticleSystem::~ParticleSystem() {
    particles.clear();
    blockRangeMap.clear();
};

void ParticleSystem::initParticles(glm::vec3 origin, glm::vec3 end, glm::vec3 interval) {
    srand(42);
    float randmax = static_cast<float>(RAND_MAX);
    glm::uvec3 counts = glm::uvec3((end.x - origin.x)/interval.x, (end.y - origin.y)/interval.y, (end.z - origin.z)/interval.z);
    //printf("%d, %d, %d\n", counts.x, counts.y, counts.z);
    n_particle = counts.x * counts.y * counts.z;
    int count = 0;
    for (int x = 0; x < counts.x; x++){
        for (int y = 0; y < counts.y; y++){
            for (int z = 0; z < counts.z; z++){
                Particle p = Particle();
                float xrand = static_cast<float>(rand())/ randmax, 
                yrand = static_cast<float>(rand())/ randmax,  
                zrand = static_cast<float>(rand())/ randmax;
                
                p.position = origin + glm::vec3(((float)x+xrand) * interval.x, ((float)y+yrand) * interval.y, ((float)z+zrand) * interval.z);
                p.velocity = glm::vec3(0.0f, 0.0f, -3.0f);
                p.blockID = particlePosToBlockID(p.position);
                particles.push_back(p);
                count ++;
            }
        }
    }
    printf("nparticle: %d\n", n_particle);
    updateSorted();
}

int ParticleSystem::particleToBlock(Particle p) {
    return particlePosToBlockID(p.position);
}

int ParticleSystem::particlePosToBlockID(glm::vec3 pos){
    int xc, yc, zc;

    xc = floor(pos.x / GRID_SIZE);
    yc = floor(pos.y / GRID_SIZE);
    zc = floor(pos.z / GRID_SIZE);
    
    return zc * blockSize.x * blockSize.y + yc * blockSize.x + xc;
}

bool ParticleSystem::compParticle(const Particle p1, const Particle p2){
    return p1.blockID < p2.blockID;
}

void ParticleSystem::updateSorted() {
    std::stable_sort(particles.begin(), particles.end(), [this](const Particle& a, const Particle& b) {
        return a.blockID < b.blockID;
    });

    blockRangeMap = std::vector<glm::uvec2>(blockSize.x * blockSize.y * blockSize.z, glm::uvec2(0, 0));
    int curr_block_id = 0;
    int left = 0;
    int right;
    for (right = 0; right < n_particle; right++) {
        if (particles[right].blockID != curr_block_id) {
            blockRangeMap[curr_block_id] = glm::uvec2(left, right);
            left = right;
            curr_block_id = particles[right].blockID;
        }
    }
    blockRangeMap[curr_block_id] = glm::uvec2(left, right);


}
