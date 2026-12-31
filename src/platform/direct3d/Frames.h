#ifndef FRAMES_H
#define FRAMES_H

// The game calculates 30 frames per second, and nothing in it may run at another speed. A faster screen gets pictures in between: what a frame draws is kept, and
// drawn again with the camera, the objects and the vertices on their way from the frame before.
#include <windows.h>
#include <d3d.h>

#include "Renderer.h"

// The matrices of a draw call that is not on the screen already. The part is by how much the picture is narrowed to make room for the sides.
struct FrameMatrices {
	D3DMATRIX world;
	D3DMATRIX view;
	D3DMATRIX projection;
	float part;
};

D3DMATRIX Multiply(const D3DMATRIX& a, const D3DMATRIX& b);
void SetMatrices(struct RendererState* state, const struct FrameMatrices& matrices);

void FramesClear(const struct Renderer* renderer, struct RendererImage* target, int clearColor, unsigned int color, int clearDepth, float depth);
void FramesDraw(const struct Renderer* renderer, struct RendererImage* target, const struct RendererState& state, const struct FrameMatrices& matrices, int kind,
	const struct RendererVertices& vertices, const unsigned short* indices, int numIndices);
// Draws what is still waiting. Before an image is read.
void FramesFinish(const struct Renderer* renderer);
// Before an image is written to or deleted: what was drawn with it cannot be drawn again.
void FramesImageChanges(const struct Renderer* renderer, const struct RendererImage* image);
// Shows a frame, and returns when it is time to calculate the next one.
void FramesShow(const struct Renderer* renderer, struct RendererImage* image, double shape);

#endif
