#version 450
#extension GL_GOOGLE_include_directive : require
// The same as the pixel shader in ../gl/Shaders.h. tools/shaders.py compiles it.

layout(location = 0) in vec4 vertexDiffuse;
layout(location = 1) in vec3 vertexSpecular;
layout(location = 2) in vec2 vertexCoords;
layout(location = 3) in float vertexDistance;

#include "state.glsl"

layout(set = 1, binding = 0) uniform texture2D image;
layout(set = 2, binding = 0) uniform sampler filters;

layout(location = 0) out vec4 result;

// D3DTA_DIFFUSE, _CURRENT (the same in the first stage), _TEXTURE, _TFACTOR
vec4 argument(int which, vec4 texel)
{
	if (which == 2)
		return texel;
	if (which == 3)
		return factor;
	return vertexDiffuse;
}

// D3DTOP_DISABLE, _SELECTARG1, _SELECTARG2, _MODULATE, _MODULATE2X, _MODULATE4X, _ADD
vec4 combine(ivec4 operation, vec4 texel)
{
	vec4 first = argument(operation.y, texel);
	vec4 second = argument(operation.z, texel);

	if (operation.x == 1)
		return vertexDiffuse;
	if (operation.x == 2)
		return first;
	if (operation.x == 3)
		return second;
	if (operation.x == 5)
		return clamp(first * second * 2.0, 0.0, 1.0);
	if (operation.x == 6)
		return clamp(first * second * 4.0, 0.0, 1.0);
	if (operation.x == 7)
		return clamp(first + second, 0.0, 1.0);
	return first * second;
}

// D3DCMP_NEVER to _ALWAYS
bool passes(float alpha)
{
	if (alphaFunction == 1)
		return false;
	if (alphaFunction == 2)
		return alpha < alphaReference;
	if (alphaFunction == 3)
		return alpha == alphaReference;
	if (alphaFunction == 4)
		return alpha <= alphaReference;
	if (alphaFunction == 5)
		return alpha > alphaReference;
	if (alphaFunction == 6)
		return alpha != alphaReference;
	if (alphaFunction == 7)
		return alpha >= alphaReference;
	return true;
}

void main()
{
	vec4 texel = textured != 0 ? texture(sampler2D(image, filters), vertexCoords) : vec4(0.0, 0.0, 0.0, 1.0);
	vec4 color = vec4(combine(colorOperation, texel).rgb, combine(alphaOperation, texel).a);

	if (!passes(color.a))
		discard;
	if (addSpecular != 0)
		color.rgb = clamp(color.rgb + vertexSpecular, 0.0, 1.0);
	if (fog != 0)
		color.rgb = mix(fogColor.rgb, color.rgb, clamp((fogEnd - vertexDistance) / (fogEnd - fogStart), 0.0, 1.0));
	result = color;
}
