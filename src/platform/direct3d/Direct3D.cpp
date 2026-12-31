// DirectDraw 7 and Direct3D 7 for systems that lack them, as far as the game uses them. It keeps the states and the memory of the surfaces, and draws with
// platform/Renderer.h. Where points and spheres are in the picture is calculated as Wine does it.
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "Platform.h"
#include "Renderer.h"

const GUID IID_IDirectDraw7 = {0x15e65ec0, 0x3b9c, 0x11d2, {0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};
const GUID IID_IDirect3D7 = {0xf5049e77, 0x4861, 0x11d2, {0xa4, 0x07, 0x00, 0xa0, 0xc9, 0x06, 0x29, 0xa8}};
static const GUID deviceId = {0xf5049e78, 0x4861, 0x11d2, {0xa4, 0x07, 0x00, 0xa0, 0xc9, 0x06, 0x29, 0xa8}};

#define NUM_RENDER_STATES 256
#define NUM_STAGES 8
#define NUM_STAGE_STATES 32
#define NUM_TRANSFORMS 32
#define NUM_LIGHTS 64
#define NUM_BLOCKS 256
// A viewport from 0 to 0, which the game sets, still has some depth. Wine has found out how much.
#define LEAST_DEPTH 0.001f
// Bits of ComputeSphereVisibility: the ball touches a plane, or is behind it. In the order left, right, top, bottom, front, back.
#define STATUS_UNION 1
#define STATUS_INTERSECTION 0x1000
#define NUM_PLANES 6

// Counts who uses an object, and frees it.
template <class Interface> class Object : public Interface {
public:
	Object() : references(1) {}
	virtual ~Object() {}
	virtual HRESULT QueryInterface(REFIID, void** object)
	{
		*object = NULL;
		return E_NOINTERFACE;
	}
	virtual ULONG AddRef() { return ++references; }
	virtual ULONG Release()
	{
		ULONG left = --references;

		if (!left)
			delete this;
		return left;
	}

private:
	ULONG references;
};

static DDPIXELFORMAT Format(DWORD flags, DWORD bits, DWORD red, DWORD green, DWORD blue, DWORD alpha)
{
	DDPIXELFORMAT format;

	memset(&format, 0, sizeof(format));
	format.dwSize = sizeof(format);
	format.dwFlags = flags;
	format.dwRGBBitCount = bits;
	format.dwRBitMask = red;
	format.dwGBitMask = green;
	format.dwBBitMask = blue;
	format.dwRGBAlphaBitMask = alpha;
	return format;
}

#define FORMAT_ALPHA 1
#define FORMAT_RGB 0x40
#define SCREEN_FORMAT Format(FORMAT_RGB, 32, 0xff0000, 0xff00, 0xff, 0)

class Clipper : public Object<IDirectDrawClipper> {
public:
	virtual HRESULT SetHWnd(DWORD, HWND) { return DD_OK; }
};

// Chosen when the first device is made; nothing draws before.
static const struct Renderer* renderer = &noRenderer;

// The size of the screen, from SetDisplayMode.
static DWORD screenWidth = 640;
static DWORD screenHeight = 480;
static int fillsScreen;

// How many pixels the picture has: in full screen as many as are shown of it, however few the game calculates with. In a window, and with /size, those of the game.
static void PicturePixels(DWORD* width, DWORD* height)
{
	int gameWidth;
	int gameHeight;
	int windowWidth;
	int windowHeight;
	int left;
	int top;
	int shownWidth;
	int shownHeight;

	if (!PlatformWantedPixels(&windowWidth, &windowHeight)) {
		if (!fillsScreen || PlatformWantedSize(&gameWidth, &gameHeight))
			return;
		PlatformWindowPixels(&windowWidth, &windowHeight);
	}
	RendererFit(0, 0, PlatformShape(), windowWidth, windowHeight, &left, &top, &shownWidth, &shownHeight);
	if (shownWidth > 0 && shownHeight > 0) {
		*width = (DWORD) shownWidth;
		*height = (DWORD) shownHeight;
	}
}

// The bits of a pixel that belong to the mask, as a number up to 255. Without a mask it is 255.
static unsigned char Channel(DWORD pixel, DWORD mask)
{
	DWORD value = pixel & mask;

	if (!mask)
		return 255;
	while (!(mask & 1)) {
		mask >>= 1;
		value >>= 1;
	}
	return (unsigned char) ((value * 255 + mask / 2) / mask);
}

// The memory that the game reads and writes, and the image that is drawn with. A lock copies from the image, if it was drawn into, and unlocking
// or the next use copies back.
class Surface : public Object<IDirectDrawSurface7> {
public:
	Surface(const DDSURFACEDESC2& wanted) : side(0), across(1.0f), down(1.0f), desc(wanted), attached(NULL), pixels(NULL), image(NULL), changed(1), readOnly(0)
	{
		isTarget = (desc.ddsCaps.dwCaps & (DDSCAPS_3DDEVICE | DDSCAPS_PRIMARYSURFACE)) != 0;
		if (!(desc.dwFlags & DDSD_WIDTH)) {
			desc.dwWidth = screenWidth;
			desc.dwHeight = screenHeight;
		}
		if (isTarget) {
			side = PlatformSide((int) desc.dwWidth);
			desc.dwWidth += (DWORD) (2 * side);
			across = (float) desc.dwWidth;
			down = (float) desc.dwHeight;
			PicturePixels(&desc.dwWidth, &desc.dwHeight);
			across = (float) desc.dwWidth / across;
			down = (float) desc.dwHeight / down;
		}
		if (!(desc.dwFlags & DDSD_PIXELFORMAT))
			desc.ddpfPixelFormat = SCREEN_FORMAT;
		desc.dwFlags |= DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT;
		desc.lPitch = (LONG) ((desc.dwWidth * desc.ddpfPixelFormat.dwRGBBitCount / 8 + 3) & ~3u);
	}
	virtual ~Surface()
	{
		if (attached)
			attached->Release();
		renderer->DeleteImage(image);
		free(pixels);
	}
	virtual HRESULT AddAttachedSurface(IDirectDrawSurface7* surface)
	{
		surface->AddRef();
		attached = surface;
		return DD_OK;
	}
	// Only used to show a picture in the window.
	virtual HRESULT Blt(RECT*, IDirectDrawSurface7* from, RECT*, DWORD, void*)
	{
		renderer->Show(((Surface*) from)->Image(), PlatformShape());
		return DD_OK;
	}
	virtual HRESULT EnumAttachedSurfaces(LPVOID, LPDDENUMSURFACESCALLBACK7) { return DD_OK; }
	virtual HRESULT Flip(IDirectDrawSurface7*, DWORD)
	{
		Surface* back = (Surface*) attached;
		struct RendererImage* shown;

		if (!back)
			return DDERR_NOTFLIPPABLE;
		shown = back->Image();
		back->image = Image();
		image = shown;
		renderer->Show(image, PlatformShape());
		return DD_OK;
	}
	virtual HRESULT GetAttachedSurface(DDSCAPS2*, IDirectDrawSurface7** surface)
	{
		*surface = attached;
		if (!attached)
			return DDERR_NOTFOUND;
		attached->AddRef();
		return DD_OK;
	}
	virtual HRESULT GetSurfaceDesc(DDSURFACEDESC2* out)
	{
		*out = desc;
		out->lpSurface = NULL;
		return DD_OK;
	}
	virtual HRESULT IsLost() { return DD_OK; }
	virtual HRESULT Lock(RECT*, DDSURFACEDESC2* out, DWORD flags, HANDLE)
	{
		if (!pixels)
			pixels = (unsigned char*) calloc(desc.dwHeight, (size_t) desc.lPitch);
		if (isTarget) {
			renderer->ReadImage(Image(), pixels);
			SwapRedAndBlue();
		}
		readOnly = (flags & DDLOCK_READONLY) != 0;
		desc.lpSurface = pixels;
		*out = desc;
		return DD_OK;
	}
	virtual HRESULT Restore() { return DD_OK; }
	virtual HRESULT SetClipper(IDirectDrawClipper*) { return DD_OK; }
	virtual HRESULT Unlock(RECT*)
	{
		if (!readOnly)
			changed = 1;
		if (isTarget)
			Image();
		return DD_OK;
	}

	struct RendererImage* Image()
	{
		if (!image)
			image = renderer->CreateImage((int) desc.dwWidth, (int) desc.dwHeight, isTarget);
		if (changed && pixels)
			Send();
		changed = 0;
		return image;
	}

	// How far the picture goes on at the left and at the right of the screen that the game knows.
	int side;
	// How many pixels of the picture one of the game's is.
	float across;
	float down;

private:
	// Pictures have the format of the screen: blue, green, red and a byte without a meaning.
	void SwapRedAndBlue()
	{
		DWORD i;

		for (i = 0; i < desc.dwWidth * desc.dwHeight; i++) {
			unsigned char blue = pixels[i * 4 + 2];

			pixels[i * 4 + 2] = pixels[i * 4];
			pixels[i * 4] = blue;
		}
	}
	void Send()
	{
		const DDPIXELFORMAT& format = desc.ddpfPixelFormat;
		DWORD alpha = format.dwFlags & FORMAT_ALPHA ? format.dwRGBAlphaBitMask : 0;
		unsigned char* converted = (unsigned char*) malloc(desc.dwWidth * desc.dwHeight * 4);
		unsigned char* out = converted;
		DWORD x;
		DWORD y;

		for (y = 0; y < desc.dwHeight; y++) {
			const unsigned char* in = pixels + y * (DWORD) desc.lPitch;

			for (x = 0; x < desc.dwWidth; x++, out += 4) {
				DWORD pixel = format.dwRGBBitCount == 32 ? ((const DWORD*) (const void*) in)[x] : ((const WORD*) (const void*) in)[x];

				out[0] = Channel(pixel, format.dwRBitMask);
				out[1] = Channel(pixel, format.dwGBitMask);
				out[2] = Channel(pixel, format.dwBBitMask);
				out[3] = Channel(pixel, alpha);
			}
		}
		renderer->WriteImage(image, converted);
		free(converted);
	}

	DDSURFACEDESC2 desc;
	IDirectDrawSurface7* attached;
	unsigned char* pixels;
	struct RendererImage* image;
	int isTarget;
	int changed;
	int readOnly;
};

static D3DMATRIX Multiply(const D3DMATRIX& a, const D3DMATRIX& b)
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

// The parts of a vertex, see D3DFVF_.
static RendererVertices Layout(DWORD format, const void* data, DWORD count)
{
	RendererVertices vertices;
	int size = 0;

	switch (format & 0xe) {
	case D3DFVF_XYZ:
		size = 12;
		break;
	case D3DFVF_XYZRHW:
	case D3DFVF_XYZB1:
		size = 16;
		break;
	}
	vertices.data = data;
	vertices.count = (int) count;
	vertices.normal = vertices.diffuse = vertices.specular = vertices.coords = -1;
	if (format & D3DFVF_NORMAL) {
		vertices.normal = size;
		size += 12;
	}
	if (format & D3DFVF_DIFFUSE) {
		vertices.diffuse = size;
		size += 4;
	}
	if (format & D3DFVF_SPECULAR) {
		vertices.specular = size;
		size += 4;
	}
	if (format >> 8 & 0xf)
		vertices.coords = size;
	vertices.size = (int) ((DWORD) size + (format >> 8 & 0xf) * 8);
	return vertices;
}

class VertexBuffer : public Object<IDirect3DVertexBuffer7> {
public:
	VertexBuffer(const D3DVERTEXBUFFERDESC& desc) : format(desc.dwFVF), vertexSize((DWORD) Layout(desc.dwFVF, NULL, 0).size), numVertices(desc.dwNumVertices)
	{
		vertices = (char*) calloc(numVertices, vertexSize);
	}
	virtual ~VertexBuffer() { free(vertices); }
	virtual HRESULT Lock(DWORD, void** data, DWORD* size)
	{
		*data = vertices;
		if (size)
			*size = numVertices * vertexSize;
		return D3D_OK;
	}
	virtual HRESULT Unlock() { return D3D_OK; }
	virtual HRESULT ProcessVertices(DWORD, DWORD to, DWORD count, IDirect3DVertexBuffer7* from, DWORD first, IDirect3DDevice7* device, DWORD);

	DWORD format;
	DWORD vertexSize;
	DWORD numVertices;
	char* vertices;
};

// The states that a block of D3DSBT_PIXELSTATE holds, according to the documentation. The game has the same lists.
static const DWORD blockRenderStates[] = {
	D3DRENDERSTATE_ALPHABLENDENABLE, D3DRENDERSTATE_ALPHAFUNC, D3DRENDERSTATE_ALPHAREF, D3DRENDERSTATE_ALPHATESTENABLE, D3DRENDERSTATE_ANTIALIAS,
	D3DRENDERSTATE_COLORKEYBLENDENABLE, D3DRENDERSTATE_DESTBLEND, D3DRENDERSTATE_DITHERENABLE, D3DRENDERSTATE_EDGEANTIALIAS, D3DRENDERSTATE_FILLMODE,
	D3DRENDERSTATE_FOGDENSITY, D3DRENDERSTATE_FOGEND, D3DRENDERSTATE_FOGSTART, D3DRENDERSTATE_LASTPIXEL, D3DRENDERSTATE_LINEPATTERN,
	D3DRENDERSTATE_SHADEMODE, D3DRENDERSTATE_SRCBLEND, D3DRENDERSTATE_STENCILENABLE, D3DRENDERSTATE_STENCILFAIL, D3DRENDERSTATE_STENCILFUNC,
	D3DRENDERSTATE_STENCILMASK, D3DRENDERSTATE_STENCILPASS, D3DRENDERSTATE_STENCILREF, D3DRENDERSTATE_STENCILWRITEMASK, D3DRENDERSTATE_STENCILZFAIL,
	D3DRENDERSTATE_STIPPLEDALPHA, D3DRENDERSTATE_TEXTUREFACTOR, D3DRENDERSTATE_TEXTUREPERSPECTIVE, D3DRENDERSTATE_WRAP0, D3DRENDERSTATE_WRAP1,
	D3DRENDERSTATE_WRAP2, D3DRENDERSTATE_WRAP3, D3DRENDERSTATE_WRAP4, D3DRENDERSTATE_WRAP5, D3DRENDERSTATE_WRAP6, D3DRENDERSTATE_WRAP7,
	D3DRENDERSTATE_ZBIAS, D3DRENDERSTATE_ZENABLE, D3DRENDERSTATE_ZFUNC, D3DRENDERSTATE_ZWRITEENABLE
};
#define NUM_BLOCK_RENDER_STATES (sizeof(blockRenderStates) / sizeof(blockRenderStates[0]))

// The states of the texture stages are all in it.
struct StateBlock {
	DWORD renderStates[NUM_BLOCK_RENDER_STATES];
	DWORD stageStates[NUM_STAGES][NUM_STAGE_STATES];
};

class Device : public Object<IDirect3DDevice7> {
public:
	Device(IDirectDrawSurface7* surface) : target(surface), texture(NULL), placed(NULL), placedSize(0)
	{
		int i;

		memset(renderStates, 0, sizeof(renderStates));
		memset(stageStates, 0, sizeof(stageStates));
		memset(transforms, 0, sizeof(transforms));
		memset(lights, 0, sizeof(lights));
		memset(&viewport, 0, sizeof(viewport));
		memset(blocks, 0, sizeof(blocks));
		for (i = 0; i < NUM_TRANSFORMS; i++)
			transforms[i]._11 = transforms[i]._22 = transforms[i]._33 = transforms[i]._44 = 1.0f;
		renderStates[D3DRENDERSTATE_CLIPPING] = TRUE;
		renderStates[D3DRENDERSTATE_CULLMODE] = D3DCULL_CCW;
		target->AddRef();
	}
	virtual ~Device()
	{
		int i;

		for (i = 0; i < NUM_BLOCKS; i++)
			free(blocks[i]);
		free(placed);
		if (texture)
			texture->Release();
		target->Release();
	}

	virtual HRESULT EnumTextureFormats(LPD3DENUMPIXELFORMATSCALLBACK callback, LPVOID context)
	{
		DDPIXELFORMAT formats[] = {
			Format(FORMAT_RGB, 32, 0xff0000, 0xff00, 0xff, 0),
			Format(FORMAT_RGB | FORMAT_ALPHA, 32, 0xff0000, 0xff00, 0xff, 0xff000000),
			Format(FORMAT_RGB, 16, 0xf800, 0x7e0, 0x1f, 0),
			Format(FORMAT_RGB | FORMAT_ALPHA, 16, 0x7c00, 0x3e0, 0x1f, 0x8000),
			Format(FORMAT_RGB | FORMAT_ALPHA, 16, 0xf00, 0xf0, 0xf, 0xf000)
		};
		unsigned int i;

		for (i = 0; i < sizeof(formats) / sizeof(formats[0]); i++) {
			if (callback(&formats[i], context) != D3DENUMRET_OK)
				break;
		}
		return D3D_OK;
	}
	virtual HRESULT BeginScene() { return D3D_OK; }
	virtual HRESULT EndScene() { return D3D_OK; }
	virtual HRESULT GetRenderTarget(IDirectDrawSurface7** surface)
	{
		target->AddRef();
		*surface = target;
		return D3D_OK;
	}
	// The game only clears all of the picture.
	virtual HRESULT Clear(DWORD, D3DRECT*, DWORD flags, D3DCOLOR color, D3DVALUE z, DWORD)
	{
		renderer->Clear(((Surface*) target)->Image(), (flags & D3DCLEAR_TARGET) != 0, color, (flags & D3DCLEAR_ZBUFFER) != 0, z);
		return D3D_OK;
	}
	virtual HRESULT SetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX* matrix)
	{
		if (state >= NUM_TRANSFORMS)
			return DDERR_INVALIDPARAMS;
		transforms[state] = *matrix;
		return D3D_OK;
	}
	virtual HRESULT GetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX* matrix)
	{
		if (state >= NUM_TRANSFORMS)
			return DDERR_INVALIDPARAMS;
		*matrix = transforms[state];
		return D3D_OK;
	}
	virtual HRESULT SetViewport(D3DVIEWPORT7* wanted)
	{
		viewport = *wanted;
		return D3D_OK;
	}
	virtual HRESULT SetLight(DWORD index, D3DLIGHT7* light)
	{
		if (index >= NUM_LIGHTS)
			return DDERR_INVALIDPARAMS;
		lights[index] = *light;
		return D3D_OK;
	}
	virtual HRESULT GetLight(DWORD index, D3DLIGHT7* light)
	{
		if (index >= NUM_LIGHTS)
			return DDERR_INVALIDPARAMS;
		*light = lights[index];
		return D3D_OK;
	}
	virtual HRESULT LightEnable(DWORD, BOOL) { return D3D_OK; }
	virtual HRESULT SetRenderState(D3DRENDERSTATETYPE state, DWORD value)
	{
		if (state >= NUM_RENDER_STATES)
			return DDERR_INVALIDPARAMS;
		renderStates[state] = value;
		return D3D_OK;
	}
	virtual HRESULT GetRenderState(D3DRENDERSTATETYPE state, DWORD* value)
	{
		if (state >= NUM_RENDER_STATES)
			return DDERR_INVALIDPARAMS;
		*value = renderStates[state];
		return D3D_OK;
	}
	virtual HRESULT DrawPrimitive(D3DPRIMITIVETYPE type, DWORD format, void* vertices, DWORD count, DWORD)
	{
		Draw(type, format, vertices, count, NULL, 0);
		return D3D_OK;
	}
	virtual HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE type, DWORD format, void* vertices, DWORD count, WORD* indices, DWORD numIndices, DWORD)
	{
		Draw(type, format, vertices, count, indices, numIndices);
		return D3D_OK;
	}
	// The indices count from the first vertex.
	virtual HRESULT DrawIndexedPrimitiveVB(D3DPRIMITIVETYPE type, IDirect3DVertexBuffer7* buffer, DWORD first, DWORD count, WORD* indices, DWORD numIndices,
		DWORD)
	{
		VertexBuffer* from = (VertexBuffer*) buffer;

		if (first >= from->numVertices)
			return DDERR_INVALIDPARAMS;
		if (count > from->numVertices - first)
			count = from->numVertices - first;
		Draw(type, from->format, from->vertices + first * from->vertexSize, count, indices, numIndices);
		return D3D_OK;
	}

	// From the matrices come the planes round what can be seen, with the space inside on the positive side.
	virtual HRESULT ComputeSphereVisibility(D3DVECTOR* centers, D3DVALUE* radii, DWORD count, DWORD, DWORD* results)
	{
		D3DMATRIX m = Widen(Projection());
		float planes[NUM_PLANES][4] = {
			{m._14 + m._11, m._24 + m._21, m._34 + m._31, m._44 + m._41},
			{m._14 - m._11, m._24 - m._21, m._34 - m._31, m._44 - m._41},
			{m._14 - m._12, m._24 - m._22, m._34 - m._32, m._44 - m._42},
			{m._14 + m._12, m._24 + m._22, m._34 + m._32, m._44 + m._42},
			{m._13, m._23, m._33, m._43},
			{m._14 - m._13, m._24 - m._23, m._34 - m._33, m._44 - m._43}
		};
		int numPlanes = renderStates[D3DRENDERSTATE_CLIPPING] ? NUM_PLANES : 0;
		DWORD i;
		int j;

		for (i = 0; i < count; i++) {
			results[i] = 0;
			for (j = 0; j < numPlanes; j++) {
				const float* plane = planes[j];
				float length = sqrtf(plane[0] * plane[0] + plane[1] * plane[1] + plane[2] * plane[2]);
				float distance = plane[0] * centers[i].x + plane[1] * centers[i].y + plane[2] * centers[i].z + plane[3];

				if (length != 0.0f)
					distance /= length;
				if (fabsf(distance) < radii[i])
					results[i] |= STATUS_UNION << j;
				if (distance < -radii[i])
					results[i] |= (DWORD) ((STATUS_UNION | STATUS_INTERSECTION) << j);
			}
		}
		return D3D_OK;
	}
	// The game only draws with the first stage.
	virtual HRESULT SetTexture(DWORD stage, IDirectDrawSurface7* surface)
	{
		if (stage)
			return D3D_OK;
		if (surface)
			surface->AddRef();
		if (texture)
			texture->Release();
		texture = surface;
		return D3D_OK;
	}
	virtual HRESULT SetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE state, DWORD value)
	{
		if (stage >= NUM_STAGES || state >= NUM_STAGE_STATES)
			return DDERR_INVALIDPARAMS;
		stageStates[stage][state] = value;
		if (state == D3DTSS_ADDRESS)
			stageStates[stage][D3DTSS_ADDRESSU] = stageStates[stage][D3DTSS_ADDRESSV] = value;
		return D3D_OK;
	}
	virtual HRESULT GetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE state, DWORD* value)
	{
		if (stage >= NUM_STAGES || state >= NUM_STAGE_STATES)
			return DDERR_INVALIDPARAMS;
		*value = stageStates[stage][state];
		return D3D_OK;
	}
	virtual HRESULT ValidateDevice(DWORD* passes)
	{
		*passes = 1;
		return D3D_OK;
	}
	virtual HRESULT ApplyStateBlock(DWORD number)
	{
		StateBlock* block = Block(number);
		DWORD i;

		if (!block)
			return DDERR_INVALIDPARAMS;
		for (i = 0; i < NUM_BLOCK_RENDER_STATES; i++)
			renderStates[blockRenderStates[i]] = block->renderStates[i];
		memcpy(stageStates, block->stageStates, sizeof(stageStates));
		return D3D_OK;
	}
	virtual HRESULT CaptureStateBlock(DWORD number)
	{
		StateBlock* block = Block(number);
		DWORD i;

		if (!block)
			return DDERR_INVALIDPARAMS;
		for (i = 0; i < NUM_BLOCK_RENDER_STATES; i++)
			block->renderStates[i] = renderStates[blockRenderStates[i]];
		memcpy(block->stageStates, stageStates, sizeof(stageStates));
		return D3D_OK;
	}
	virtual HRESULT DeleteStateBlock(DWORD number)
	{
		if (!Block(number))
			return DDERR_INVALIDPARAMS;
		free(blocks[number]);
		blocks[number] = NULL;
		return D3D_OK;
	}
	// The game makes only those of D3DSBT_PIXELSTATE. 0 is no block.
	virtual HRESULT CreateStateBlock(D3DSTATEBLOCKTYPE, DWORD* number)
	{
		DWORD i;

		for (i = 1; i < NUM_BLOCKS && blocks[i]; i++)
			;
		if (i == NUM_BLOCKS)
			return DDERR_OUTOFMEMORY;
		blocks[i] = (StateBlock*) calloc(1, sizeof(StateBlock));
		*number = i;
		return CaptureStateBlock(i);
	}

	// The point in the picture, and 1 / w.
	void Project(const float* in, float* out)
	{
		D3DMATRIX m = Projection();
		float x = in[0] * m._11 + in[1] * m._21 + in[2] * m._31 + m._41;
		float y = in[0] * m._12 + in[1] * m._22 + in[2] * m._32 + m._42;
		float z = in[0] * m._13 + in[1] * m._23 + in[2] * m._33 + m._43;
		float w = in[0] * m._14 + in[1] * m._24 + in[2] * m._34 + m._44;

		out[0] = x / w * (float) viewport.dwWidth / 2 + (float) viewport.dwWidth / 2 + (float) viewport.dwX;
		out[1] = -y / w * (float) viewport.dwHeight / 2 + (float) viewport.dwHeight / 2 + (float) viewport.dwY;
		out[2] = z / w * (viewport.dvMaxZ - viewport.dvMinZ) + viewport.dvMinZ;
		out[3] = 1 / w;
	}

private:
	D3DMATRIX Projection()
	{
		return Multiply(Multiply(transforms[D3DTRANSFORMSTATE_WORLD], transforms[D3DTRANSFORMSTATE_VIEW]), transforms[D3DTRANSFORMSTATE_PROJECTION]);
	}

	// Makes room for the sides: the screen that the game knows gets narrower, in the middle of the picture. Project leaves this out, because the game calculates with
	// places on its own screen.
	D3DMATRIX Widen(D3DMATRIX m)
	{
		int side = ((Surface*) target)->side;
		float part;

		if (side) {
			part = (float) viewport.dwWidth / (float) (viewport.dwWidth + (DWORD) (2 * side));
			m._11 *= part;
			m._21 *= part;
			m._31 *= part;
			m._41 *= part;
		}
		return m;
	}

	// For drawing; Project takes the viewport as it is, and so gives 0.
	float MaxZ()
	{
		float least = viewport.dvMinZ + LEAST_DEPTH;

		return viewport.dvMaxZ > least ? viewport.dvMaxZ : least;
	}
	StateBlock* Block(DWORD number) { return number < NUM_BLOCKS ? blocks[number] : NULL; }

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
	static float Float(DWORD bits)
	{
		float value;

		memcpy(&value, &bits, sizeof(value));
		return value;
	}

	// Whether all vertices on the screen have the same 1 / w.
	static int IsFlat(const RendererVertices& vertices)
	{
		const char* vertex = (const char*) vertices.data;
		int i;

		for (i = 1; i < vertices.count; i++) {
			if (((const float*) (const void*) (vertex + i * vertices.size))[3] != ((const float*) (const void*) vertex)[3])
				return 0;
		}
		return 1;
	}

	// Vertices on the screen of the game, where they are in the picture.
	const void* Place(const RendererVertices& vertices, const Surface* picture)
	{
		size_t size = (size_t) (vertices.count * vertices.size);
		int i;

		if (!picture->side && picture->across == 1.0f && picture->down == 1.0f)
			return vertices.data;
		if (size > placedSize) {
			free(placed);
			placed = (char*) malloc(size);
			placedSize = size;
		}
		if (size)
			memcpy(placed, vertices.data, size);
		for (i = 0; i < vertices.count; i++) {
			float* place = (float*) (void*) (placed + i * vertices.size);

			place[0] = (place[0] + (float) picture->side) * picture->across;
			place[1] *= picture->down;
		}
		return placed;
	}

	void Draw(DWORD type, DWORD format, const void* data, DWORD count, const WORD* indices, DWORD numIndices)
	{
		RendererVertices vertices = Layout(format, data, count);
		struct RendererState state;
		const DWORD* stage = stageStates[0];
		int i;

		// The renderer compares states as bytes.
		memset(&state, 0, sizeof(state));
		state.onScreen = (format & 0xe) == D3DFVF_XYZRHW;
		if (!state.onScreen) {
			D3DMATRIX toEye = Multiply(transforms[D3DTRANSFORMSTATE_WORLD], transforms[D3DTRANSFORMSTATE_VIEW]);
			D3DMATRIX toScreen = Widen(Multiply(toEye, transforms[D3DTRANSFORMSTATE_PROJECTION]));


			memcpy(state.matrix, &toScreen, sizeof(state.matrix));
			state.distance[0] = toEye._13;
			state.distance[1] = toEye._23;
			state.distance[2] = toEye._33;
			state.distance[3] = toEye._43;
			state.coordsFromNormal = stage[D3DTSS_TEXCOORDINDEX] == D3DTSS_TCI_CAMERASPACENORMAL;
			if (state.coordsFromNormal) {
				D3DMATRIX change = transforms[0];

				if (stage[D3DTSS_TEXTURETRANSFORMFLAGS] != D3DTTFF_DISABLE)
					change = transforms[D3DTRANSFORMSTATE_TEXTURE0];
				NormalMatrix(toEye, state.normalMatrix);
				memcpy(state.coordsMatrix, &change, sizeof(state.coordsMatrix));
			}
		}
		else {
			state.flat = IsFlat(vertices);
			vertices.data = Place(vertices, (Surface*) target);
		}
		state.minZ = viewport.dvMinZ;
		state.maxZ = MaxZ();
		state.texture = texture ? ((Surface*) texture)->Image() : NULL;
		state.linearMin = stage[D3DTSS_MINFILTER] == D3DTFG_LINEAR;
		state.linearMag = stage[D3DTSS_MAGFILTER] == D3DTFG_LINEAR;
		state.wrapU = stage[D3DTSS_ADDRESSU] == D3DTADDRESS_WRAP;
		state.wrapV = stage[D3DTSS_ADDRESSV] == D3DTADDRESS_WRAP;
		for (i = 0; i < 3; i++) {
			state.colorOperation[i] = (int) stage[D3DTSS_COLOROP + i];
			state.alphaOperation[i] = (int) stage[D3DTSS_ALPHAOP + i];
		}
		state.factor = renderStates[D3DRENDERSTATE_TEXTUREFACTOR];
		state.specular = renderStates[D3DRENDERSTATE_SPECULARENABLE] != 0;
		state.fog = renderStates[D3DRENDERSTATE_FOGENABLE] &&
			(renderStates[D3DRENDERSTATE_FOGTABLEMODE] == D3DFOG_LINEAR || renderStates[D3DRENDERSTATE_FOGVERTEXMODE] == D3DFOG_LINEAR);
		state.fogColor = renderStates[D3DRENDERSTATE_FOGCOLOR];
		state.fogStart = Float(renderStates[D3DRENDERSTATE_FOGSTART]);
		state.fogEnd = Float(renderStates[D3DRENDERSTATE_FOGEND]);
		state.alphaTest = renderStates[D3DRENDERSTATE_ALPHATESTENABLE] != 0;
		state.alphaFunction = (int) renderStates[D3DRENDERSTATE_ALPHAFUNC];
		state.alphaReference = renderStates[D3DRENDERSTATE_ALPHAREF] & 0xff;
		state.blend = renderStates[D3DRENDERSTATE_ALPHABLENDENABLE] != 0;
		state.sourceBlend = (int) renderStates[D3DRENDERSTATE_SRCBLEND];
		state.targetBlend = (int) renderStates[D3DRENDERSTATE_DESTBLEND];
		state.depthTest = renderStates[D3DRENDERSTATE_ZENABLE] != D3DZB_FALSE;
		state.depthWrite = renderStates[D3DRENDERSTATE_ZWRITEENABLE] != 0;
		state.depthFunction = (int) renderStates[D3DRENDERSTATE_ZFUNC];
		state.cull = (int) renderStates[D3DRENDERSTATE_CULLMODE];
		renderer->Draw(((Surface*) target)->Image(), &state, (int) type, &vertices, indices, (int) numIndices);
	}

	IDirectDrawSurface7* target;
	IDirectDrawSurface7* texture;
	StateBlock* blocks[NUM_BLOCKS];
	DWORD renderStates[NUM_RENDER_STATES];
	DWORD stageStates[NUM_STAGES][NUM_STAGE_STATES];
	D3DMATRIX transforms[NUM_TRANSFORMS];
	D3DLIGHT7 lights[NUM_LIGHTS];
	D3DVIEWPORT7 viewport;
	char* placed;
	size_t placedSize;
};

HRESULT VertexBuffer::ProcessVertices(DWORD, DWORD to, DWORD count, IDirect3DVertexBuffer7* from, DWORD first, IDirect3DDevice7* device, DWORD)
{
	VertexBuffer* source = (VertexBuffer*) from;
	DWORD i;

	if (to + count > numVertices || first + count > source->numVertices)
		return DDERR_INVALIDPARAMS;
	for (i = 0; i < count; i++)
		((Device*) device)->Project((float*) (void*) (source->vertices + (first + i) * source->vertexSize), (float*) (void*) (vertices + (to + i) * vertexSize));
	return D3D_OK;
}

class Direct3D : public Object<IDirect3D7> {
public:
	virtual HRESULT EnumDevices(LPD3DENUMDEVICESCALLBACK7 callback, LPVOID context)
	{
		char description[] = "Draws with OpenGL";
		char name[] = "OpenGL";
		D3DDEVICEDESC7 desc;

		memset(&desc, 0, sizeof(desc));
		desc.dwDevCaps = D3DDEVCAPS_HWRASTERIZATION;
		desc.dpcTriCaps.dwRasterCaps = D3DPRASTERCAPS_FOGTABLE;
		desc.dwMinTextureWidth = desc.dwMinTextureHeight = 1;
		desc.dwMaxTextureWidth = desc.dwMaxTextureHeight = 2048;
		desc.wMaxTextureBlendStages = desc.wMaxSimultaneousTextures = NUM_STAGES;
		desc.deviceGUID = deviceId;
		callback(description, name, &desc, context);
		return D3D_OK;
	}
	virtual HRESULT CreateDevice(REFGUID, IDirectDrawSurface7* target, IDirect3DDevice7** result)
	{
		const char* problem;

		renderer = StartRenderer(&problem);
		// The game would go on without a picture, and crash.
		if (problem) {
			char text[512];

			snprintf(text, sizeof(text), "No picture: %s", problem);
			PlatformFail(text);
		}
		*result = new Device(target);
		return D3D_OK;
	}
	virtual HRESULT CreateVertexBuffer(D3DVERTEXBUFFERDESC* desc, IDirect3DVertexBuffer7** buffer, DWORD)
	{
		*buffer = new VertexBuffer(*desc);
		return D3D_OK;
	}
	virtual HRESULT EnumZBufferFormats(REFGUID, LPD3DENUMPIXELFORMATSCALLBACK callback, LPVOID context)
	{
		DDPIXELFORMAT format = Format(DDPF_ZBUFFER, 32, 0, 0xffffffff, 0, 0);

		callback(&format, context);
		return D3D_OK;
	}
};

class DirectDraw : public Object<IDirectDraw7> {
public:
	virtual HRESULT QueryInterface(REFIID id, void** object)
	{
		if (!(id == IID_IDirect3D7))
			return E_NOINTERFACE;
		*object = new Direct3D;
		return S_OK;
	}
	virtual HRESULT CreateClipper(DWORD, IDirectDrawClipper** clipper, IUnknown*)
	{
		*clipper = new Clipper;
		return DD_OK;
	}
	virtual HRESULT CreateSurface(DDSURFACEDESC2* desc, IDirectDrawSurface7** surface, IUnknown*)
	{
		*surface = new Surface(*desc);
		if (desc->ddsCaps.dwCaps & DDSCAPS_FLIP) {
			Surface* back = new Surface(*desc);

			(*surface)->AddAttachedSurface(back);
			back->Release();
		}
		return DD_OK;
	}
	virtual HRESULT EnumDisplayModes(DWORD, DDSURFACEDESC2*, LPVOID context, LPDDENUMMODESCALLBACK2 callback)
	{
		// Those that the game knows. The screen keeps its own, and the picture is made as large as it fits.
		static const int sizes[][2] = {{640, 480}, {800, 600}, {1024, 768}, {1280, 1024}};
		DDSURFACEDESC2 mode;
		int width;
		int height;
		unsigned int i;

		for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
			if (PlatformWantedSize(&width, &height) && (width != sizes[i][0] || height != sizes[i][1]))
				continue;
			memset(&mode, 0, sizeof(mode));
			mode.dwSize = sizeof(mode);
			mode.dwWidth = (DWORD) sizes[i][0];
			mode.dwHeight = (DWORD) sizes[i][1];
			mode.dwRefreshRate = 60;
			mode.ddpfPixelFormat = SCREEN_FORMAT;
			callback(&mode, context);
		}
		return DD_OK;
	}
	virtual HRESULT FlipToGDISurface() { return DD_OK; }
	virtual HRESULT GetCaps(DDCAPS* driver, DDCAPS*)
	{
		if (driver)
			driver->dwVidMemTotal = driver->dwVidMemFree = 64 << 20;
		return DD_OK;
	}
	virtual HRESULT RestoreAllSurfaces() { return DD_OK; }
	virtual HRESULT SetCooperativeLevel(HWND, DWORD level)
	{
		fillsScreen = (level & DDSCL_FULLSCREEN) != 0;
		if (fillsScreen)
			PlatformFillScreen();
		return DD_OK;
	}
	virtual HRESULT SetDisplayMode(DWORD width, DWORD height, DWORD, DWORD, DWORD)
	{
		screenWidth = width;
		screenHeight = height;
		return DD_OK;
	}
};

HRESULT DirectDrawCreateEx(GUID*, void** ddraw, REFIID, IUnknown*)
{
	*ddraw = (IDirectDraw7*) new DirectDraw;
	return DD_OK;
}

HRESULT DirectDrawEnumerateEx(LPDDENUMCALLBACKEX callback, LPVOID context, DWORD)
{
	char description[] = "Primary Display Driver";
	char name[] = "display";

	callback(NULL, description, name, context, NULL);
	return DD_OK;
}
