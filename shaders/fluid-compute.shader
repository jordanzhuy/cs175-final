#version 430 core

const float PI = 3.1415926535897932384626f;
const float pRadius = 0.005f;
const float pRSupport = pRadius * 4.0f;
const float gravityConstant = -9.8f;
const float pDensity0 = 1000.0f;
const float pMass = 5.24e-4f;
const float pVolume = 5.24e-7f;
const float dt = 3e-4;
const float EPS = 1e-5;
const float pressureExp = 7.0f;
const float stiffness = 5.0f;

layout (local_size_x = 256) in; // Number of threads in a workgroup


struct Particle {
    vec3 position;
    vec3 velocity;
    vec3 accleration;
    vec3 colorField;
    float density;
    float pressure;
    float neighborCount;
};

layout(std430, binding = 0) buffer ParticleBuffer {
    Particle particles[];
};


uniform int particleCount;
uniform vec3 boundLow;  
uniform vec3 boundHigh;
uniform int passNum;
uniform float viscosityExp;

float cubicSpline(vec3 r, float h) {
    float r_mag = length(r);
    float q = r_mag / h;
    float sig = 8 / (PI * pow(h, 3));
    if (q < 0 || q > 1) {
        return 0.0f;
    }
    if (0.0f <= q && q <= 0.5f) {
        return (sig * ((6 * (pow(q, 3) - pow(q, 2))) + 1));
    }
    else if (0.5f <= q && q <= 1.0f){
        return (sig * 2 * (pow((1-q), 3)));
    }
    return 0;
}

vec3 cubicSplineGradient(vec3 r, float h) {

    float r_mag = length(r);
    if (r_mag < EPS) {
        return vec3(0.0); 
    }
    float q = r_mag / h;
    float sig = 8 / (PI * pow(h, 3));
    vec3 dq = r / (h * r_mag);
    if (0.5f < q && q <= 1) {
        return -6.0f * pow((1 - q),2) * sig * dq ;
    }
    else if (0.0f < q && q <= 0.5f) {
        return 6.0f * (3 * pow(q,2) - 2*q) * sig * dq;
    }
    else {  
        return vec3(0,0,0);
    }
}
void updateDensityAndPressure(inout Particle p, uint selfid){
    p.density = 0.0f;
    int neighborCount = 0;
    
    for (uint j = 0; j < particleCount; j++) {
        Particle p_j = particles[j];
        vec3 r_ij = p.position - p_j.position;
        float r_mag = length(r_ij);
        if (selfid == j || r_mag > pRSupport) {
            continue;
        }
        neighborCount += 1;
        p.density += pVolume * pDensity0 * (cubicSpline(r_ij, pRSupport));
    }
    p.density = max(p.density, pDensity0);
    p.pressure = stiffness * (pow((p.density / pDensity0), pressureExp) - 1.0);
    p.neighborCount = float(neighborCount);
}


void updatePosition(inout Particle p, vec3 to) {
    int collide = 0;
    if (to.x < boundLow.x) {
        to.x = boundLow.x;
        p.velocity.x *= -1 * 0.8f;
    }

    if (to.y < boundLow.y) {
        to.y = boundLow.y;
        p.velocity.y *= -1 * 0.8f;
    }

    if (to.z < boundLow.z) {
        to.z = boundLow.z;
        p.velocity.z *= -1 * 0.8f;
    }

    if (to.x > boundHigh.x) {
        to.x = boundHigh.x;
        p.velocity.x *= -1 * 0.8f;
    }

    if (to.y > boundHigh.y) {
        to.y = boundHigh.y;
        p.velocity.y *= -1 * 0.8f;
    }

    if (to.z > boundHigh.z) {
        to.z = boundHigh.z;
        p.velocity.z *= -1 * 0.8f;
    }
    p.position = to + p.velocity * dt;
    
}

void updateParticle(inout Particle p, uint selfid) {
    vec3 viscosityAcc = vec3(0.0f, 0.0f, 0.0f);
    vec3 pressureAcc = vec3(0.0f, 0.0f, 0.0f);
    vec3 cS = vec3(0.0f, 0.0f, 0.0f); 
    for (uint j = 0; j < particleCount; j++) {
        Particle p_j = particles[j];
        vec3 r_ij = p.position - p_j.position;
        float rij_mag = length(r_ij);
        if (selfid == j || rij_mag > pRSupport) {
            continue;
        }
        
        vec3 cubSplGradient = cubicSplineGradient(r_ij, pRSupport);
        // possibly reverse r_ij
        viscosityAcc += (pMass / p_j.density) * (dot(p.velocity-p_j.velocity, r_ij) / (pow(rij_mag, 2.0f) + 0.01 * pow(pRSupport,2))) * cubSplGradient;          
        pressureAcc += pMass * ((p.pressure / pow(p.density,2)) + (p_j.pressure / pow(p_j.density,2))) * cubSplGradient;
        cS += (pMass / p.density) * pow(pRSupport * pRSupport - rij_mag * rij_mag, 2) *cubicSpline(r_ij, pRSupport) * r_ij;
    }

    p.colorField = normalize(cS);
    viscosityAcc *= (10 * pow(10, viscosityExp));
    p.accleration = vec3(0.0f, gravityConstant, 0.0f);
    p.accleration += viscosityAcc;
    p.accleration -= pressureAcc;
    p.velocity += dt * p.accleration;
    p.velocity = clamp(p.velocity, vec3(-50,-50,-50), vec3(50,50,50));
    updatePosition(p, p.position + dt * p.velocity);
}

void main() {
    uint id = gl_GlobalInvocationID.x;
    if (id >= particleCount) return;

    if (passNum == 0) {
        updateDensityAndPressure(particles[id], id);
    }
    else if (passNum == 1) {
        updateParticle(particles[id], id);
    }
    
    // particles[id].position.y -= 0.001;
    // Optionally, store any other physics calculations (like velocity) in other components
}