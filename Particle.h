#ifndef PARTICLE_H
#define PARTICLE_H


#define R_P 0.005f
#define V_P0 0.000025f
#define R_S 0.025f
#define GRAVITY 9.8f
#define DENSITY_0 1000.0f
#define M_P 0.000025f
#define GRID_SIZE 0.025f
#define CONTAINER_X 0.6f
#define CONTAINER_Y 0.6f
#define CONTAINER_Z 0.6f

#include <vector>
#include <glm/glm.hpp>
using std::vector;

struct Particle {
    alignas(16) glm::vec3 position;
    alignas(16) glm::vec3 velocity;
    alignas(16) glm::vec3 accleration;
    float density;
    float pressure;
    glm::uint blockID;
    int neightborCount;
};

class ParticleSystem {
public:
    ParticleSystem();
    ~ParticleSystem();
    void initParticles(glm::vec3 origin, glm::vec3 end, glm::vec3 interval);
    void updateSorted();
    int particlePosToBlockID(glm::vec3 pos);
    int particleToBlock(Particle p);
    vector<Particle> particles;
    vector<glm::uvec2> blockRangeMap;
    vector<int> neighborOffset;

    glm::uvec3 blockSize = glm::uvec3(floor(CONTAINER_X / GRID_SIZE), 
        floor(CONTAINER_Z / GRID_SIZE), 
        floor(CONTAINER_Y / GRID_SIZE));
    glm::vec3 boundLow = glm::vec3(0,0,0);
    glm::vec3 boundHigh = glm::vec3(CONTAINER_X,CONTAINER_Y,CONTAINER_Z);
    
    int n_particle;

private:
    bool compParticle(const Particle p1, const Particle p2);
    

};

#endif