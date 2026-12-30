// struct Constants in Renderer.cpp has the same order.
layout(set = 0, binding = 0, std140) uniform State {
	mat4 matrix;
	mat4 coordsMatrix;
	mat3 normalMatrix;
	vec4 distanceFactors;
	vec4 factor;
	vec4 fogColor;
	ivec4 colorOperation;
	ivec4 alphaOperation;
	vec2 size;
	float depthSteps;
	float alphaReference;
	float fogStart;
	float fogEnd;
	int onScreen;
	int isFlat;
	int coordsFromNormal;
	int textured;
	int addSpecular;
	int fog;
	int alphaFunction;
};
