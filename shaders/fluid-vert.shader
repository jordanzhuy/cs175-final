#version 330

in vec3 myPosition;
//in float myDensity;
//in int neighborCount;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat4 modelMatrix;
//out float particleDensity;
//out vec3 particlePosition;
//out int particleNeighborCount;

void main()
{
	gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(myPosition, 1.0);
    gl_PointSize = 1.5;
    //particleDensity = myDensity;
    //particleNeighborCount = neighborCount;
}

