#version 450
#extension GL_GOOGLE_include_directive : require
// The same as the vertex shader in ../gl/Shaders.h, which explains it. tools/shaders.py compiles it.

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec4 diffuse;
layout(location = 3) in vec4 specular;
layout(location = 4) in vec2 coords;

#include "state.glsl"

layout(location = 0) out vec4 vertexDiffuse;
layout(location = 1) out vec3 vertexSpecular;
layout(location = 2) out vec2 vertexCoords;
layout(location = 3) out float vertexDistance;

void main()
{
	if (onScreen != 0) {
		float w = isFlat == 0 && position.w != 0.0 ? 1.0 / position.w : 1.0;
		vec2 place = (position.xy * 2.0 + 63.0 / 64.0) / size - 1.0;
		float depth = floor(clamp(position.z, 0.0, 1.0) * depthSteps + 0.5) / depthSteps;
		gl_Position = vec4(place, depth, 1.0) * w;
		vertexDistance = position.z;
	} else {
		vec4 place = matrix * vec4(position.xyz, 1.0);
		vec2 halfPixel = place.w * (63.0 / 64.0) / size;
		gl_Position = vec4(place.x + halfPixel.x, halfPixel.y - place.y, place.z, place.w);
		vertexDistance = abs(dot(vec4(position.xyz, 1.0), distanceFactors));
	}
	if (coordsFromNormal != 0)
		vertexCoords = (coordsMatrix * vec4(normalMatrix * normal, 1.0)).xy;
	else
		vertexCoords = coords;
	// The bytes of a colour are blue, green, red, alpha.
	vertexDiffuse = diffuse.bgra;
	vertexSpecular = specular.bgr;
	gl_PointSize = 1.0;
}
