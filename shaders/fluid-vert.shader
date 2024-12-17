#version 330

in vec3 myPosition;
in vec3 myColorField;
in float myNeighborCount;

//in float myDensity;
//in int neighborCount;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat4 modelMatrix;
out vec3 particleNormal;
out vec3 particlePosition;
out float particleDepth;
out float particleNeighborCount;
//out float particleDensity;
//out vec3 particlePosition;
//out int particleNeighborCount;

void main()
{
	gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(myPosition, 1.0);
    gl_PointSize = 8.5;
    particleNormal = myColorField;
    particlePosition = gl_Position.xyz;
    particleNeighborCount = myNeighborCount;
    particleDepth = gl_Position.z;
    //particleDensity = myDensity;
    //particleNeighborCount = neighborCount;
}

