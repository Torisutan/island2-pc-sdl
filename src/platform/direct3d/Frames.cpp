#include "Frames.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "Platform.h"

#define FRAMES_PER_SECOND 30
// What goes further than this in one frame has jumped: a place in the world, and a part of the width of the picture.
#define LONGEST_WAY 20.0f
#define LONGEST_PART 0.15f
// The same for a texture that moves over a thing, in parts of its width. Pictures of an animation that lie side by side in one texture are further apart.
#define LONGEST_SHIFT 0.06f
#define NUM_VIEWS 16
#define NUM_CHAINS 1024

struct Command {
	struct RendererImage* target;
	// Clears the picture, or else draws.
	int clears;
	int clearColor;
	unsigned int color;
	int clearDepth;
	float depth;

	struct RendererState state;
	struct FrameMatrices matrices;
	// The number of the camera in this frame.
	int view;
	int kind;
	// The data of the vertices is at this place of the memory, and so are the indices.
	struct RendererVertices vertices;
	size_t firstVertex;
	size_t firstIndex;
	int numIndices;
	// What the same thing has in common in two frames, and about where it is.
	unsigned int key;
	// Of all its vertices.
	unsigned int shape;
	float place[3];
	// The one of the frame before, or -1.
	int before;
	int taken;
	int next;
};

struct Frame {
	struct Command* commands;
	int numCommands;
	int maxCommands;
	char* memory;
	size_t used;
	size_t size;
	D3DMATRIX views[NUM_VIEWS];
	int numViews;
	// It cannot be drawn again.
	int broken;
};

static struct Frame frames[2];
static struct Frame* frame = &frames[0];
static struct Frame* last = &frames[1];
static int numDrawn;
static int matched;
static char* moved;
static size_t movedSize;
// When the time of the frame that is shown next begins.
static long long begin;

D3DMATRIX Multiply(const D3DMATRIX& a, const D3DMATRIX& b)
{
	D3DMATRIX result;
	const float* left = &a._11;
	const float* right = &b._11;
	float* out = &result._11;
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++)
			out[i * 4 + j] = left[i * 4] * right[j] + left[i * 4 + 1] * right[4 + j] + left[i * 4 + 2] * right[8 + j] + left[i * 4 + 3] * right[12 + j];
	}
	return result;
}

// Normals turn with the inverse of the transposed matrix.
static void NormalMatrix(const D3DMATRIX& m, float* out)
{
	float determinant;
	int i;

	out[0] = m._22 * m._33 - m._23 * m._32;
	out[1] = m._23 * m._31 - m._21 * m._33;
	out[2] = m._21 * m._32 - m._22 * m._31;
	out[3] = m._32 * m._13 - m._33 * m._12;
	out[4] = m._33 * m._11 - m._31 * m._13;
	out[5] = m._31 * m._12 - m._32 * m._11;
	out[6] = m._12 * m._23 - m._13 * m._22;
	out[7] = m._13 * m._21 - m._11 * m._23;
	out[8] = m._11 * m._22 - m._12 * m._21;
	determinant = m._11 * out[0] + m._12 * out[1] + m._13 * out[2];
	if (determinant != 0.0f) {
		for (i = 0; i < 9; i++)
			out[i] /= determinant;
	}
}

void SetMatrices(struct RendererState* state, const struct FrameMatrices& matrices)
{
	D3DMATRIX toEye = Multiply(matrices.world, matrices.view);
	D3DMATRIX toScreen = Multiply(toEye, matrices.projection);

	if (matrices.part != 1.0f) {
		toScreen._11 *= matrices.part;
		toScreen._21 *= matrices.part;
		toScreen._31 *= matrices.part;
		toScreen._41 *= matrices.part;
	}
	memcpy(state->matrix, &toScreen, sizeof(state->matrix));
	state->distance[0] = toEye._13;
	state->distance[1] = toEye._23;
	state->distance[2] = toEye._33;
	state->distance[3] = toEye._43;
	if (state->coordsFromNormal)
		NormalMatrix(toEye, state->normalMatrix);
}

static int Keeps()
{
	return !IsTestMode() || PlatformWantedBetween() >= 0;
}

static size_t Keep(const void* data, size_t size)
{
	size_t place = (frame->used + 15) & ~(size_t) 15;

	if (place + size > frame->size) {
		frame->size = (place + size) * 2;
		frame->memory = (char*) realloc(frame->memory, frame->size);
	}
	if (size)
		memcpy(frame->memory + place, data, size);
	frame->used = place + size;
	return place;
}

static struct Command* NewCommand(struct RendererImage* target)
{
	struct Command* command;

	if (frame->numCommands == frame->maxCommands) {
		frame->maxCommands = frame->maxCommands * 2 + 256;
		frame->commands = (struct Command*) realloc((void*) frame->commands, (size_t) frame->maxCommands * sizeof(struct Command));
	}
	command = &frame->commands[frame->numCommands++];
	memset((void*) command, 0, sizeof(*command));
	command->target = target;
	command->before = -1;
	matched = 0;
	return command;
}

static unsigned int Hash(unsigned int hash, const void* data, size_t size)
{
	const unsigned char* bytes = (const unsigned char*) data;

	while (size--)
		hash = (hash ^ *bytes++) * 16777619u;
	return hash;
}

static unsigned int HashWords(const void* data, size_t size)
{
	const unsigned int* words = (const unsigned int*) data;
	unsigned int hash = 2166136261u;

	for (size /= sizeof(*words); size--;)
		hash = (hash ^ *words++) * 16777619u;
	return hash;
}

static const float* Position(const char* data, const struct RendererVertices& vertices, int number)
{
	return (const float*) (const void*) (data + number * vertices.size);
}

// About where a draw call is: the middle of three of its vertices.
static void FindPlace(struct Command* command, const char* data)
{
	const D3DMATRIX& world = command->matrices.world;
	float middle[3] = {0.0f, 0.0f, 0.0f};
	int i;
	int j;

	if (!command->vertices.count)
		return;
	for (i = 0; i < 3; i++) {
		const float* position = Position(data, command->vertices, (command->vertices.count - 1) * i / 2);

		for (j = 0; j < 3; j++)
			middle[j] += position[j] / 3.0f;
	}
	if (command->state.onScreen) {
		command->place[0] = middle[0];
		command->place[1] = middle[1];
		return;
	}
	command->place[0] = middle[0] * world._11 + middle[1] * world._21 + middle[2] * world._31 + world._41;
	command->place[1] = middle[0] * world._12 + middle[1] * world._22 + middle[2] * world._32 + world._42;
	command->place[2] = middle[0] * world._13 + middle[1] * world._23 + middle[2] * world._33 + world._43;
}

// Begins the frame anew.
static void Forget()
{
	frame->numCommands = 0;
	frame->numViews = 0;
	frame->used = 0;
	frame->broken = 0;
	numDrawn = 0;
	matched = 0;
}

void FramesClear(const struct Renderer* renderer, struct RendererImage* target, int clearColor, unsigned int color, int clearDepth, float depth)
{
	struct Command* command;

	if (!Keeps()) {
		renderer->Clear(target, clearColor, color, clearDepth, depth);
		return;
	}
	// Nothing is left of what was drawn before, as in the frames that a test does not show.
	if (clearColor && clearDepth)
		Forget();
	command = NewCommand(target);
	command->clears = 1;
	command->clearColor = clearColor;
	command->color = color;
	command->clearDepth = clearDepth;
	command->depth = depth;
}

void FramesDraw(const struct Renderer* renderer, struct RendererImage* target, const struct RendererState& state, const struct FrameMatrices& matrices, int kind,
	const struct RendererVertices& vertices, const unsigned short* indices, int numIndices)
{
	struct Command* command;
	int common[6];
	int i;

	if (!Keeps()) {
		renderer->Draw(target, &state, kind, &vertices, indices, numIndices);
		return;
	}
	command = NewCommand(target);
	command->state = state;
	command->matrices = matrices;
	command->kind = kind;
	command->vertices = vertices;
	command->firstVertex = Keep(vertices.data, (size_t) vertices.count * (size_t) vertices.size);
	command->numIndices = indices ? numIndices : -1;
	if (indices)
		command->firstIndex = Keep(indices, (size_t) numIndices * sizeof(*indices));
	if (!state.onScreen) {
		for (i = frame->numViews - 1; i >= 0 && memcmp(&frame->views[i], &matrices.view, sizeof(matrices.view)); i--)
			;
		if (i < 0 && frame->numViews < NUM_VIEWS)
			frame->views[i = frame->numViews++] = matrices.view;
		command->view = i;
	}
	common[0] = kind;
	common[1] = vertices.count;
	common[2] = vertices.size;
	common[3] = command->numIndices;
	common[4] = state.onScreen;
	common[5] = state.blend;
	command->key = Hash(Hash(2166136261u, common, sizeof(common)), &state.texture, sizeof(state.texture));
	command->shape = HashWords(frame->memory + command->firstVertex, (size_t) vertices.count * (size_t) vertices.size);
	FindPlace(command, (const char*) vertices.data);
}

static float Between(float from, float to, float part)
{
	return from + (to - from) * part;
}

// A matrix on its way to another. Its rows keep their lengths: on a straight way, something that turns would shrink.
static D3DMATRIX MatrixBetween(const D3DMATRIX& from, const D3DMATRIX& to, float part)
{
	D3DMATRIX result;
	const float* a = &from._11;
	const float* b = &to._11;
	float* out = &result._11;
	int i;
	int j;

	for (i = 0; i < 16; i++)
		out[i] = Between(a[i], b[i], part);
	for (i = 0; i < 12; i += 4) {
		float lengthA = sqrtf(a[i] * a[i] + a[i + 1] * a[i + 1] + a[i + 2] * a[i + 2]);
		float lengthB = sqrtf(b[i] * b[i] + b[i + 1] * b[i + 1] + b[i + 2] * b[i + 2]);
		float length = sqrtf(out[i] * out[i] + out[i + 1] * out[i + 1] + out[i + 2] * out[i + 2]);

		for (j = 0; j < 3 && length > 0.0f; j++)
			out[i + j] *= Between(lengthA, lengthB, part) / length;
	}
	return result;
}

static void FindEye(const D3DMATRIX& view, float* eye)
{
	eye[0] = -(view._41 * view._11 + view._42 * view._12 + view._43 * view._13);
	eye[1] = -(view._41 * view._21 + view._42 * view._22 + view._43 * view._23);
	eye[2] = -(view._41 * view._31 + view._42 * view._32 + view._43 * view._33);
}

// The camera goes from one place to the other. The matrix has not its place, but that of the origin of the world, which can be far away.
static D3DMATRIX ViewBetween(const D3DMATRIX& from, const D3DMATRIX& to, float part)
{
	D3DMATRIX result = MatrixBetween(from, to, part);
	float a[3];
	float b[3];
	float eye[3];
	int i;

	FindEye(from, a);
	FindEye(to, b);
	for (i = 0; i < 3; i++)
		eye[i] = Between(a[i], b[i], part);
	result._41 = -(eye[0] * result._11 + eye[1] * result._21 + eye[2] * result._31);
	result._42 = -(eye[0] * result._12 + eye[1] * result._22 + eye[2] * result._32);
	result._43 = -(eye[0] * result._13 + eye[1] * result._23 + eye[2] * result._33);
	return result;
}

// Whether the picture shows another place than the one before: then there is nothing in between.
static int IsCut()
{
	int i;

	if (!last->numViews || frame->numViews != last->numViews)
		return 1;
	for (i = 0; i < frame->numViews; i++) {
		const D3DMATRIX& a = last->views[i];
		const D3DMATRIX& b = frame->views[i];
		float from[3];
		float to[3];

		FindEye(a, from);
		FindEye(b, to);
		if (fabsf(from[0] - to[0]) + fabsf(from[1] - to[1]) + fabsf(from[2] - to[2]) > LONGEST_WAY)
			return 1;
		if (a._13 * b._13 + a._23 * b._23 + a._33 * b._33 < 0.7f)
			return 1;
	}
	return 0;
}

// How far a thing has gone, and how far it is from where it should have been if it had moved as the one before it: parts of a figure are drawn one after the other.
static void Distances(const struct Command& now, const struct Command& before, const float* move, float* way, float* error)
{
	float x = now.place[0] - before.place[0];
	float y = now.place[1] - before.place[1];
	float z = now.place[2] - before.place[2];

	*way = fabsf(x) + fabsf(y) + fabsf(z);
	*error = fabsf(x - move[0]) + fabsf(y - move[1]) + fabsf(z - move[2]);
	if (*error > *way)
		*error = *way;
}

// How far something may go in a frame.
static float Longest(const struct Command& command, int width)
{
	return command.state.onScreen ? LONGEST_PART * (float) width : LONGEST_WAY;
}

// Finds what was drawn in the frame before: the same texture and number of vertices, and the nearest of these.
static void Match(int width)
{
	static int chains[NUM_CHAINS];
	int cut;
	int pass;
	int i;
	int j;

	if (matched)
		return;
	matched = 1;
	cut = IsCut();
	for (i = 0; i < frame->numCommands; i++)
		frame->commands[i].before = -1;
	for (i = 0; i < NUM_CHAINS; i++)
		chains[i] = -1;
	for (i = last->numCommands - 1; i >= 0; i--) {
		last->commands[i].taken = 0;
		last->commands[i].next = chains[last->commands[i].key % NUM_CHAINS];
		chains[last->commands[i].key % NUM_CHAINS] = i;
	}
	// First what has not moved, whose place nothing else may take; then what has the same vertices, as the parts of figures; then the rest.
	for (pass = 0; pass < 3; pass++) {
		float moves[2][3] = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};

		for (i = 0; i < frame->numCommands; i++) {
			struct Command& command = frame->commands[i];
			float* move = moves[command.state.onScreen];
			float longest = pass ? Longest(command, width) : 1e-6f;
			float nearest = longest;

			if (command.clears || (cut && !command.state.onScreen))
				continue;
			for (j = command.before < 0 ? chains[command.key % NUM_CHAINS] : -1; j >= 0; j = last->commands[j].next) {
				const struct Command& other = last->commands[j];
				float way;
				float error;

				if (other.taken || other.clears || other.key != command.key || other.vertices.count != command.vertices.count ||
					other.vertices.size != command.vertices.size || (pass < 2 && other.shape != command.shape))
					continue;
				Distances(command, other, move, &way, &error);
				if (way >= longest || error >= nearest)
					continue;
				nearest = error;
				command.before = j;
			}
			if (command.before >= 0) {
				last->commands[command.before].taken = 1;
				for (j = 0; j < 3; j++)
					move[j] = command.place[j] - last->commands[command.before].place[j];
			}
		}
	}
	// The camera also moves for what is new.
	if (cut)
		last->numViews = 0;
}

static void ColorBetween(const char* from, char* to, int place, float part)
{
	int i;

	for (i = place; place >= 0 && i < place + 4; i++)
		to[i] = (char) (unsigned char) (Between((float) (unsigned char) from[i], (float) (unsigned char) to[i], part) + 0.5f);
}

// How far the texture has moved at a vertex. Where it is repeated, a whole width makes no difference.
static float Shift(const struct Command& command, const char* from, const char* to, int number, int direction)
{
	size_t place = (size_t) (number * command.vertices.size + command.vertices.coords) + (size_t) direction * sizeof(float);
	float shift = *(const float*) (const void*) (to + place) - *(const float*) (const void*) (from + place);

	if (direction ? command.state.wrapV : command.state.wrapU)
		shift -= floorf(shift + 0.5f);
	return shift;
}

// The vertices on their way, if they move by themselves and none of them jumps.
static const void* VerticesBetween(const struct Command& command, const struct Command& before, float part, float longest)
{
	const char* to = frame->memory + command.firstVertex;
	const char* from = last->memory + before.firstVertex;
	size_t size = (size_t) command.vertices.count * (size_t) command.vertices.size;
	int parts = command.state.onScreen ? 2 : 3;
	int shifts = !command.state.onScreen && command.vertices.coords >= 0;
	int i;
	int j;

	if (!size || !memcmp(from, to, size))
		return to;
	if (size > movedSize) {
		free(moved);
		moved = (char*) malloc(size);
		movedSize = size;
	}
	memcpy(moved, to, size);
	for (i = 0; i < command.vertices.count; i++) {
		const float* a = Position(from, command.vertices, i);
		float* b = (float*) (void*) (moved + i * command.vertices.size);

		for (j = 0; j < parts; j++) {
			if (!(fabsf(a[j] - b[j]) < longest))
				return to;
			b[j] = Between(a[j], b[j], part);
		}
		ColorBetween(from + i * command.vertices.size, moved + i * command.vertices.size, command.vertices.diffuse, part);
		ColorBetween(from + i * command.vertices.size, moved + i * command.vertices.size, command.vertices.specular, part);
		for (j = 0; shifts && j < 2; j++) {
			if (!(fabsf(Shift(command, from, to, i, j)) < LONGEST_SHIFT))
				shifts = 0;
		}
	}
	for (i = 0; shifts && i < command.vertices.count; i++) {
		float* coords = (float*) (void*) (moved + i * command.vertices.size + command.vertices.coords);

		for (j = 0; j < 2; j++)
			coords[j] -= Shift(command, from, to, i, j) * (1.0f - part);
	}
	return moved;
}

static void DrawCommand(const struct Renderer* renderer, const struct Command& command, float part, int width)
{
	const unsigned short* indices = command.numIndices < 0 ? NULL : (const unsigned short*) (const void*) (frame->memory + command.firstIndex);
	int numIndices = command.numIndices < 0 ? 0 : command.numIndices;
	struct RendererVertices vertices = command.vertices;
	struct RendererState state = command.state;

	if (command.clears) {
		renderer->Clear(command.target, command.clearColor, command.color, command.clearDepth, command.depth);
		return;
	}
	vertices.data = frame->memory + command.firstVertex;
	if (part < 1.0f) {
		const struct Command* before = command.before < 0 ? NULL : &last->commands[command.before];

		if (before)
			vertices.data = VerticesBetween(command, *before, part, Longest(command, width));
		if (!state.onScreen) {
			struct FrameMatrices matrices = command.matrices;

			if (before) {
				matrices.world = MatrixBetween(before->matrices.world, matrices.world, part);
				matrices.projection = before->matrices.projection;
				for (int i = 0; i < 16; i++)
					(&matrices.projection._11)[i] = Between((&before->matrices.projection._11)[i], (&command.matrices.projection._11)[i], part);
			}
			if (command.view >= 0 && command.view < last->numViews)
				matrices.view = ViewBetween(last->views[command.view], matrices.view, part);
			SetMatrices(&state, matrices);
		}
	}
	renderer->Draw(command.target, &state, command.kind, &vertices, indices, numIndices);
}

// Draws the frame from its beginning, at a part of the way from the last one.
static void DrawFrame(const struct Renderer* renderer, float part)
{
	int width = 0;
	int height;
	int i;

	if (part < 1.0f) {
		PlatformPicturePixels(&width, &height);
		Match(width);
	}
	for (i = 0; i < frame->numCommands; i++)
		DrawCommand(renderer, frame->commands[i], part, width);
	numDrawn = frame->numCommands;
}

void FramesFinish(const struct Renderer* renderer)
{
	int percent = IsTestMode() ? PlatformWantedBetween() : 100;

	if (percent >= 0 && percent < 100 && !numDrawn && !frame->broken) {
		DrawFrame(renderer, (float) percent / 100.0f);
		return;
	}
	for (; numDrawn < frame->numCommands; numDrawn++)
		DrawCommand(renderer, frame->commands[numDrawn], 1.0f, 0);
}

void FramesImageChanges(const struct Renderer* renderer, const struct RendererImage* image)
{
	int i;

	for (i = 0; i < frame->numCommands; i++) {
		if (frame->commands[i].target == image || frame->commands[i].state.texture == image) {
			FramesFinish(renderer);
			frame->broken = 1;
			return;
		}
	}
}

// The next frame begins, and this one becomes the last.
static void Turn()
{
	struct Frame* old = last;

	last = frame;
	frame = old;
	Forget();
}

void FramesShow(const struct Renderer* renderer, struct RendererImage* image, double shape)
{
	long long second = SystemCounterFrequency();
	long long length = second / FRAMES_PER_SECOND;
	long long now = SystemCounter();
	long long refresh = second / PlatformRefreshRate();
	int shown = 0;

	if (IsTestMode() || PlatformIsLoading()) {
		FramesFinish(renderer);
		renderer->Show(image, shape);
		Turn();
		begin = SystemCounter();
		return;
	}
	// The computer was too slow, or something else took the time: go on from here.
	if (now > begin + length || now < begin - length)
		begin = now;
	// It has to begin with a new picture, or the old one would shine through.
	if (!frame->numCommands || !frame->commands[0].clears || !frame->commands[0].clearColor || !frame->commands[0].clearDepth)
		frame->broken = 1;
	if (!PlatformShowsBetween())
		frame->broken = 1;
	while (!shown || (!frame->broken && now + refresh / 2 < begin + length)) {
		float part = (float) (now - begin) / (float) length;

		if (frame->broken)
			FramesFinish(renderer);
		else
			DrawFrame(renderer, part < 0.0f ? 0.0f : part);
		renderer->Show(image, shape);
		shown = 1;
		// A driver that does not wait for the screen would let this run as fast as it can.
		while (SystemCounter() < now + refresh / 2)
			SystemSleep(1);
		now = SystemCounter();
	}
	while (SystemCounter() + refresh / 2 < begin + length)
		SystemSleep(1);
	begin += length;
	Turn();
}
