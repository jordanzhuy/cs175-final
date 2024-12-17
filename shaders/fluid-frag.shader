#version 330


uniform vec3 lightPos;
uniform vec3 eyePos;
uniform int drawNormal;
in vec3 particleNormal;
in vec3 particlePosition;
in float particleDepth;
in float particleNeighborCount;
in vec3 lightPosition;
in vec3 eyePosition;
out vec4 outputColor;

void main() {
	//float normalizedDensity = clamp((particleDensity - 1000.0f) / (2000.0f - 0.0f), 0.0, 1.0);
	//vec3 lowColor = vec3(0.0, 0.1, 1.0);  // Blue
    //vec3 highColor = vec3(1.0, 0.1, 0.0); // Red
    //vec3 color = mix(lowColor, highColor, normalizedDensity);
    
    vec2 coord = gl_PointCoord - vec2(0.5); // Center gl_PointCoord at (0.5, 0.5)
    float dist = length(coord);            // Calculate distance from center
    
    vec3 lightColor = vec3(0.8, 0.8, 1.0);
    vec3 diffuseColor = lightColor * max(dot(normalize(lightPos-particlePosition), particleNormal), 0.5);
    //outputColor = vec4(1-particleDepth, 1-particleDepth , 1-particleDepth, 1.0 );
    if (drawNormal == 1){
        if (dist > 0.5) {
            discard;  // Discard fragments outside the circle
        }
        outputColor = vec4(particleNormal, 1.0);
        return;
    }
    
    if (particleNeighborCount<=10){
        if (dist > 0.1) {
            discard;  // Discard fragments outside the circle
        }
        outputColor = vec4(mix( diffuseColor, vec3(1.0,1.0,1.0), 0.9), 0.7);
    }
    else if (particleNeighborCount<=30){
        if (dist > 0.15) {
            discard;  // Discard fragments outside the circle
        }
        outputColor = vec4(mix( diffuseColor, vec3(1.0,1.0,1.0), 0.5), 0.7);
    }
    else {
        if (dist > 0.5) {
            discard;  // Discard fragments outside the circle
        }
        outputColor = vec4(lightColor * max(dot(normalize(lightPos-particlePosition), particleNormal), 0.5), 0.9);
    }
    
    
    
    
    //outputColor = vec4(particleNeighborCount, 0, 0, 0.9);
}
