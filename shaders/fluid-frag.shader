#version 330

//in float particleDensity;
//in int particleNeighborCount;
//in vec3 particlePosition;
out vec4 outputColor;

void main() {
	//float normalizedDensity = clamp((particleDensity - 1000.0f) / (2000.0f - 0.0f), 0.0, 1.0);
	//vec3 lowColor = vec3(0.0, 0.1, 1.0);  // Blue
    //vec3 highColor = vec3(1.0, 0.1, 0.0); // Red
    //vec3 color = mix(lowColor, highColor, normalizedDensity);

    outputColor = vec4(1,0,0, 1.0f);

}
