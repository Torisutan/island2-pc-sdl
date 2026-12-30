// Draws with OpenGL 3.3 or OpenGL ES 3.0.
#define GL_GLEXT_PROTOTYPES 0
#include <SDL3/SDL_opengl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Platform.h"
#include "Renderer.h"
#include "gl/Shaders.h"

// OpenGL 1.1 has no types for its functions.
typedef void (APIENTRY* PFNBINDTEXTURE)(GLenum, GLuint);
typedef void (APIENTRY* PFNBLENDFUNC)(GLenum, GLenum);
typedef void (APIENTRY* PFNCAPABILITY)(GLenum);
typedef void (APIENTRY* PFNDELETETEXTURES)(GLsizei, const GLuint*);
typedef void (APIENTRY* PFNDEPTHMASK)(GLboolean);
typedef void (APIENTRY* PFNDEPTHRANGE)(GLdouble, GLdouble);
typedef void (APIENTRY* PFNDEPTHRANGEF)(GLfloat, GLfloat);
typedef void (APIENTRY* PFNDRAWARRAYS)(GLenum, GLint, GLsizei);
typedef void (APIENTRY* PFNDRAWELEMENTS)(GLenum, GLsizei, GLenum, const void*);
typedef void (APIENTRY* PFNGENTEXTURES)(GLsizei, GLuint*);
typedef GLenum (APIENTRY* PFNGETERROR)();
typedef void (APIENTRY* PFNPIXELSTORE)(GLenum, GLint);
typedef void (APIENTRY* PFNREADPIXELS)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*);
typedef void (APIENTRY* PFNTEXIMAGE)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
typedef void (APIENTRY* PFNTEXPARAMETER)(GLenum, GLenum, GLint);
typedef void (APIENTRY* PFNTEXSUBIMAGE)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void*);
typedef void (APIENTRY* PFNVIEWPORT)(GLint, GLint, GLsizei, GLsizei);

// In a structure, so that the names do not meet those of the system's library.
static struct {
#define GL_FUNCTION(type, name) type name;
#include "gl/Functions.h"
#undef GL_FUNCTION
	// One of these two.
	PFNDEPTHRANGE glDepthRange;
	PFNDEPTHRANGEF glDepthRangef;
} gl;

enum { POSITION, NORMAL, DIFFUSE, SPECULAR, COORDS };

struct RendererImage {
	int width;
	int height;
	GLuint texture;
	// Only of a picture to draw into.
	GLuint framebuffer;
	GLuint depth;
};

// Memory of the graphics card for vertices and indices. Each draw takes the next piece; at the end it gets new memory.
struct Stream {
	GLenum kind;
	GLuint buffer;
	int size;
	int used;
};

static struct Stream vertexStream = {GL_ARRAY_BUFFER, 0, 8 << 20, 0};
static struct Stream indexStream = {GL_ELEMENT_ARRAY_BUFFER, 0, 2 << 20, 0};

static int started;
// By the filters for smaller and larger, and by whether it repeats in both directions.
static GLuint samplers[2][2][2][2];
static struct {
	GLint size, onScreen, isFlat, depthSteps, matrix, distanceFactors, coordsFromNormal, normalMatrix, coordsMatrix, textured, colorOperation, alphaOperation, factor,
		addSpecular, fog, fogColor, fogStart, fogEnd, alphaFunction, alphaReference;
} uniforms;
// What OpenGL is set to; valid if knownState.
static struct RendererState current;
static struct RendererImage* currentTarget;
static int knownState;

static void Fail(const char* what)
{
	fprintf(stderr, "OpenGL: %s\n", what);
	exit(1);
}

static GLuint Compile(GLenum kind, const char* source)
{
	const char* parts[2];
	GLuint shader = gl.glCreateShader(kind);
	GLint good;
	char text[1024];

	parts[0] = PlatformIsGLES() ? "#version 300 es\nprecision highp float;\nprecision highp int;\n" : "#version 330 core\n";
	parts[1] = source;
	gl.glShaderSource(shader, 2, parts, NULL);
	gl.glCompileShader(shader);
	gl.glGetShaderiv(shader, GL_COMPILE_STATUS, &good);
	if (!good) {
		gl.glGetShaderInfoLog(shader, sizeof(text), NULL, text);
		Fail(text);
	}
	return shader;
}

static void StartProgram()
{
	GLuint program = gl.glCreateProgram();
	GLint good;
	char text[1024];

	gl.glAttachShader(program, Compile(GL_VERTEX_SHADER, vertexShader));
	gl.glAttachShader(program, Compile(GL_FRAGMENT_SHADER, pixelShader));
	gl.glBindAttribLocation(program, POSITION, "position");
	gl.glBindAttribLocation(program, NORMAL, "normal");
	gl.glBindAttribLocation(program, DIFFUSE, "diffuse");
	gl.glBindAttribLocation(program, SPECULAR, "specular");
	gl.glBindAttribLocation(program, COORDS, "coords");
	gl.glLinkProgram(program);
	gl.glGetProgramiv(program, GL_LINK_STATUS, &good);
	if (!good) {
		gl.glGetProgramInfoLog(program, sizeof(text), NULL, text);
		Fail(text);
	}
	gl.glUseProgram(program);
#define FIND(name) uniforms.name = gl.glGetUniformLocation(program, #name)
	FIND(size);
	FIND(onScreen);
	FIND(isFlat);
	FIND(depthSteps);
	FIND(matrix);
	FIND(distanceFactors);
	FIND(coordsFromNormal);
	FIND(normalMatrix);
	FIND(coordsMatrix);
	FIND(textured);
	FIND(colorOperation);
	FIND(alphaOperation);
	FIND(factor);
	FIND(addSpecular);
	FIND(fog);
	FIND(fogColor);
	FIND(fogStart);
	FIND(fogEnd);
	FIND(alphaFunction);
	FIND(alphaReference);
#undef FIND
	gl.glUniform1i(gl.glGetUniformLocation(program, "image"), 0);
}

static const char* Start()
{
	GLuint array;
	int i;

	if (started)
		return NULL;
	if (!PlatformGLFunction("glGetError"))
		return "there is no OpenGL 3.3 and no OpenGL ES 3.0";
#define GL_FUNCTION(type, name) \
	if (!(gl.name = (type) PlatformGLFunction(#name))) \
		return "the function " #name " is missing";
#include "gl/Functions.h"
#undef GL_FUNCTION
	if (PlatformIsGLES())
		gl.glDepthRangef = (PFNDEPTHRANGEF) PlatformGLFunction("glDepthRangef");
	else
		gl.glDepthRange = (PFNDEPTHRANGE) PlatformGLFunction("glDepthRange");
	if (!gl.glDepthRange && !gl.glDepthRangef)
		return "the function glDepthRange is missing";
	StartProgram();
	gl.glGenVertexArrays(1, &array);
	gl.glBindVertexArray(array);
	gl.glEnableVertexAttribArray(POSITION);
	gl.glGenBuffers(1, &vertexStream.buffer);
	gl.glGenBuffers(1, &indexStream.buffer);
	gl.glBindBuffer(GL_ARRAY_BUFFER, vertexStream.buffer);
	gl.glBufferData(GL_ARRAY_BUFFER, vertexStream.size, NULL, GL_STREAM_DRAW);
	gl.glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexStream.buffer);
	gl.glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexStream.size, NULL, GL_STREAM_DRAW);
	gl.glGenSamplers(16, &samplers[0][0][0][0]);
	for (i = 0; i < 16; i++) {
		GLuint sampler = (&samplers[0][0][0][0])[i];

		gl.glSamplerParameteri(sampler, GL_TEXTURE_MIN_FILTER, i & 8 ? GL_LINEAR : GL_NEAREST);
		gl.glSamplerParameteri(sampler, GL_TEXTURE_MAG_FILTER, i & 4 ? GL_LINEAR : GL_NEAREST);
		gl.glSamplerParameteri(sampler, GL_TEXTURE_WRAP_S, i & 2 ? GL_REPEAT : GL_CLAMP_TO_EDGE);
		gl.glSamplerParameteri(sampler, GL_TEXTURE_WRAP_T, i & 1 ? GL_REPEAT : GL_CLAMP_TO_EDGE);
	}
	gl.glActiveTexture(GL_TEXTURE0);
	gl.glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	gl.glPixelStorei(GL_PACK_ALIGNMENT, 4);
	gl.glDisable(GL_DITHER);
	started = 1;
	return NULL;
}

static void Clear(struct RendererImage* target, int clearColor, unsigned int color, int clearDepth, float depth);

static struct RendererImage* CreateImage(int width, int height, int isTarget)
{
	struct RendererImage* image = (struct RendererImage*) calloc(1, sizeof(*image));

	image->width = width;
	image->height = height;
	gl.glGenTextures(1, &image->texture);
	gl.glBindTexture(GL_TEXTURE_2D, image->texture);
	knownState = 0;
	gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	// There is only this one level.
	gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
	if (isTarget) {
		gl.glGenRenderbuffers(1, &image->depth);
		gl.glBindRenderbuffer(GL_RENDERBUFFER, image->depth);
		gl.glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT32F, width, height);
		gl.glGenFramebuffers(1, &image->framebuffer);
		gl.glBindFramebuffer(GL_FRAMEBUFFER, image->framebuffer);
		gl.glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, image->texture, 0);
		gl.glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, image->depth);
		if (gl.glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
			Fail("cannot draw into a picture");
		Clear(image, 1, 0, 1, 1.0f);
	}
	return image;
}

static void DeleteImage(struct RendererImage* image)
{
	if (!image)
		return;
	if (image->framebuffer) {
		gl.glDeleteFramebuffers(1, &image->framebuffer);
		gl.glDeleteRenderbuffers(1, &image->depth);
	}
	gl.glDeleteTextures(1, &image->texture);
	knownState = 0;
	free(image);
}

static void WriteImage(struct RendererImage* image, const unsigned char* pixels)
{
	gl.glBindTexture(GL_TEXTURE_2D, image->texture);
	knownState = 0;
	gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, image->width, image->height, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
}

static void ReadImage(struct RendererImage* image, unsigned char* pixels)
{
	knownState = 0;
	gl.glBindFramebuffer(GL_FRAMEBUFFER, image->framebuffer);
	gl.glReadPixels(0, 0, image->width, image->height, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
}

static void SetColor(GLint uniform, unsigned int color)
{
	float parts[4];

	parts[0] = (color >> 16 & 0xff) / 255.0f;
	parts[1] = (color >> 8 & 0xff) / 255.0f;
	parts[2] = (color & 0xff) / 255.0f;
	parts[3] = (color >> 24) / 255.0f;
	gl.glUniform4fv(uniform, 1, parts);
}

static void Clear(struct RendererImage* target, int clearColor, unsigned int color, int clearDepth, float depth)
{
	float parts[4];

	knownState = 0;
	gl.glBindFramebuffer(GL_FRAMEBUFFER, target->framebuffer);
	parts[0] = (color >> 16 & 0xff) / 255.0f;
	parts[1] = (color >> 8 & 0xff) / 255.0f;
	parts[2] = (color & 0xff) / 255.0f;
	parts[3] = (color >> 24) / 255.0f;
	if (clearColor)
		gl.glClearBufferfv(GL_COLOR, 0, parts);
	if (clearDepth) {
		gl.glDepthMask(GL_TRUE);
		gl.glClearBufferfv(GL_DEPTH, 0, &depth);
	}
}

static void Switch(GLenum capability, int on)
{
	if (on)
		gl.glEnable(capability);
	else
		gl.glDisable(capability);
}

static GLenum BlendFactor(int factor)
{
	static const GLenum factors[] = {GL_ONE, GL_ZERO, GL_ONE, GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_DST_ALPHA,
		GL_ONE_MINUS_DST_ALPHA, GL_DST_COLOR, GL_ONE_MINUS_DST_COLOR, GL_SRC_ALPHA_SATURATE};

	return factor >= 0 && factor < (int) (sizeof(factors) / sizeof(factors[0])) ? factors[factor] : GL_ONE;
}

static void Apply(struct RendererImage* target, const struct RendererState* state)
{
	if (!knownState || target != currentTarget) {
		gl.glBindFramebuffer(GL_FRAMEBUFFER, target->framebuffer);
		gl.glViewport(0, 0, target->width, target->height);
		gl.glUniform2f(uniforms.size, (float) target->width, (float) target->height);
	}
	else if (!memcmp(state, &current, sizeof(current)))
		return;
	gl.glUniform1i(uniforms.onScreen, state->onScreen);
	gl.glUniform1i(uniforms.isFlat, state->flat);
	gl.glUniform1f(uniforms.depthSteps, (state->maxZ - state->minZ) * 16777216.0f);
	gl.glUniformMatrix4fv(uniforms.matrix, 1, GL_FALSE, state->matrix);
	gl.glUniform4fv(uniforms.distanceFactors, 1, state->distance);
	gl.glUniform1i(uniforms.coordsFromNormal, state->coordsFromNormal);
	if (state->coordsFromNormal) {
		gl.glUniformMatrix3fv(uniforms.normalMatrix, 1, GL_FALSE, state->normalMatrix);
		gl.glUniformMatrix4fv(uniforms.coordsMatrix, 1, GL_FALSE, state->coordsMatrix);
	}
	gl.glUniform1i(uniforms.textured, state->texture != NULL);
	gl.glUniform3iv(uniforms.colorOperation, 1, state->colorOperation);
	gl.glUniform3iv(uniforms.alphaOperation, 1, state->alphaOperation);
	SetColor(uniforms.factor, state->factor);
	gl.glUniform1i(uniforms.addSpecular, state->specular);
	gl.glUniform1i(uniforms.fog, state->fog);
	SetColor(uniforms.fogColor, state->fogColor);
	gl.glUniform1f(uniforms.fogStart, state->fogStart);
	gl.glUniform1f(uniforms.fogEnd, state->fogEnd);
	gl.glUniform1i(uniforms.alphaFunction, state->alphaTest ? state->alphaFunction : 8);
	gl.glUniform1f(uniforms.alphaReference, state->alphaReference / 255.0f);
	gl.glBindTexture(GL_TEXTURE_2D, state->texture ? state->texture->texture : 0);
	gl.glBindSampler(0, samplers[state->linearMin][state->linearMag][state->wrapU][state->wrapV]);
	Switch(GL_BLEND, state->blend);
	gl.glBlendFunc(BlendFactor(state->sourceBlend), BlendFactor(state->targetBlend));
	Switch(GL_DEPTH_TEST, state->depthTest);
	gl.glDepthMask(state->depthWrite != 0);
	// Both count the comparisons in the same order, OpenGL from GL_NEVER, Direct3D from 1.
	gl.glDepthFunc(GL_NEVER + state->depthFunction - 1);
	if (gl.glDepthRange)
		gl.glDepthRange(state->minZ, state->maxZ);
	else
		gl.glDepthRangef(state->minZ, state->maxZ);
	// 1 none, 2 clockwise, 3 counterclockwise. The picture is upside down, which turns that round.
	Switch(GL_CULL_FACE, state->cull != 1);
	gl.glCullFace(state->cull == 2 ? GL_FRONT : GL_BACK);
	memcpy(&current, state, sizeof(current));
	currentTarget = target;
	knownState = 1;
}

// Returns where in the buffer the data are now.
static int Send(struct Stream* stream, const void* data, int size)
{
	int place;
	void* memory;

	if (size > stream->size)
		Fail("too many vertices");
	if (stream->used + size > stream->size) {
		gl.glBufferData(stream->kind, stream->size, NULL, GL_STREAM_DRAW);
		stream->used = 0;
	}
	place = stream->used;
	memory = gl.glMapBufferRange(stream->kind, place, size, GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT | GL_MAP_UNSYNCHRONIZED_BIT);
	if (!memory)
		Fail("no memory for vertices");
	memcpy(memory, data, size);
	gl.glUnmapBuffer(stream->kind);
	stream->used = (place + size + 3) & ~3;
	return place;
}

static void SetPart(int part, int numbers, GLenum type, int size, int place, float otherwise)
{
	if (place < 0) {
		gl.glDisableVertexAttribArray(part);
		gl.glVertexAttrib4f(part, otherwise, otherwise, otherwise, otherwise);
	} else {
		gl.glEnableVertexAttribArray(part);
		gl.glVertexAttribPointer(part, numbers, type, type == GL_UNSIGNED_BYTE, size, (const void*) (size_t) place);
	}
}

static void Draw(struct RendererImage* target, const struct RendererState* state, int kind, const struct RendererVertices* vertices,
	const unsigned short* indices, int numIndices)
{
	static const GLenum kinds[] = {GL_TRIANGLES, GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN};
	int start;

	if (vertices->count <= 0 || (indices && numIndices <= 0) || kind < 1 || kind > 6)
		return;
	Apply(target, state);
	start = Send(&vertexStream, vertices->data, vertices->count * vertices->size);
#define PLACE(offset) ((offset) < 0 ? -1 : start + (offset))
	SetPart(POSITION, state->onScreen ? 4 : 3, GL_FLOAT, vertices->size, start, 0.0f);
	SetPart(NORMAL, 3, GL_FLOAT, vertices->size, PLACE(vertices->normal), 0.0f);
	SetPart(DIFFUSE, 4, GL_UNSIGNED_BYTE, vertices->size, PLACE(vertices->diffuse), 1.0f);
	SetPart(SPECULAR, 4, GL_UNSIGNED_BYTE, vertices->size, PLACE(vertices->specular), 0.0f);
	SetPart(COORDS, 2, GL_FLOAT, vertices->size, PLACE(vertices->coords), 0.0f);
#undef PLACE
	if (indices) {
		int first = Send(&indexStream, indices, numIndices * sizeof(*indices));

		gl.glDrawElements(kinds[kind], numIndices, GL_UNSIGNED_SHORT, (const void*) (size_t) first);
	}
	else
		gl.glDrawArrays(kinds[kind], 0, vertices->count);
}

static void Show(struct RendererImage* image)
{
	static const float black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	int width;
	int height;
	int shownWidth;
	int shownHeight;
	int left;
	int bottom;
	GLenum error;

	PlatformWindowPixels(&width, &height);
	knownState = 0;
	shownWidth = image->width;
	shownHeight = image->height;
	// The game draws for a screen of 4:3, also with 1280 x 1024 pixels.
	if (width != shownWidth || height != shownHeight) {
		shownWidth = width;
		shownHeight = width * 3 / 4;
		if (shownHeight > height) {
			shownHeight = height;
			shownWidth = height * 4 / 3;
		}
	}
	left = (width - shownWidth) / 2;
	bottom = (height - shownHeight) / 2;
	gl.glBindFramebuffer(GL_FRAMEBUFFER, 0);
	gl.glClearBufferfv(GL_COLOR, 0, black);
	gl.glBindFramebuffer(GL_READ_FRAMEBUFFER, image->framebuffer);
	gl.glBlitFramebuffer(0, 0, image->width, image->height, left, bottom + shownHeight, left + shownWidth, bottom, GL_COLOR_BUFFER_BIT,
		shownWidth == image->width && shownHeight == image->height ? GL_NEAREST : GL_LINEAR);
	PlatformShowGL();
	while ((error = gl.glGetError()) != GL_NO_ERROR)
		fprintf(stderr, "OpenGL: error %x\n", error);
}

const struct Renderer openGLRenderer = {Start, CreateImage, DeleteImage, WriteImage, ReadImage, Clear, Draw, Show};
