// DirectDraw 7 and Direct3D 7 without a picture, for systems that lack them. Everything the game can ask for has an answer: what it set before, the size
// and the memory of its surfaces, and where points and spheres are in the picture. The last is calculated as Wine does it.
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <stdlib.h>
#include <string.h>

const GUID IID_IDirectDraw7 = {0x15e65ec0, 0x3b9c, 0x11d2, {0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};
const GUID IID_IDirect3D7 = {0xf5049e77, 0x4861, 0x11d2, {0xa4, 0x07, 0x00, 0xa0, 0xc9, 0x06, 0x29, 0xa8}};
static const GUID deviceId = {0xf5049e78, 0x4861, 0x11d2, {0xa4, 0x07, 0x00, 0xa0, 0xc9, 0x06, 0x29, 0xa8}};

#define NUM_RENDER_STATES 256
#define NUM_STAGES 8
#define NUM_STAGE_STATES 32
#define NUM_TRANSFORMS 32
#define NUM_LIGHTS 64
#define NUM_BLOCKS 256
// Bits of ComputeSphereVisibility: the ball touches a plane, or is behind it. In the order left, right, top, bottom, front, back.
#define STATUS_UNION 0x40
#define STATUS_INTERSECTION 0x1000
#define NUM_PLANES 6

// Counts who uses an object, and frees it.
template <class Interface> class Object : public Interface {
public:
	Object() : count(1) {}
	virtual ~Object() {}
	virtual HRESULT QueryInterface(REFIID, void** object)
	{
		*object = NULL;
		return E_NOINTERFACE;
	}
	virtual ULONG AddRef() { return ++count; }
	virtual ULONG Release()
	{
		ULONG left = --count;

		if (!left)
			delete this;
		return left;
	}

private:
	ULONG count;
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

class Surface : public Object<IDirectDrawSurface7> {
public:
	Surface(const DDSURFACEDESC2& wanted) : desc(wanted), attached(NULL)
	{
		if (!(desc.dwFlags & DDSD_WIDTH)) {
			desc.dwWidth = 640;
			desc.dwHeight = 480;
		}
		if (!(desc.dwFlags & DDSD_PIXELFORMAT))
			desc.ddpfPixelFormat = SCREEN_FORMAT;
		desc.dwFlags |= DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT;
		desc.lPitch = (desc.dwWidth * desc.ddpfPixelFormat.dwRGBBitCount / 8 + 3) & ~3;
		pixels = (char*) calloc(desc.dwHeight, desc.lPitch);
		desc.lpSurface = pixels;
	}
	virtual ~Surface()
	{
		if (attached)
			attached->Release();
		free(pixels);
	}
	virtual HRESULT AddAttachedSurface(IDirectDrawSurface7* surface)
	{
		surface->AddRef();
		attached = surface;
		return DD_OK;
	}
	virtual HRESULT Blt(RECT*, IDirectDrawSurface7*, RECT*, DWORD, void*) { return DD_OK; }
	virtual HRESULT EnumAttachedSurfaces(LPVOID, LPDDENUMSURFACESCALLBACK7) { return DD_OK; }
	virtual HRESULT Flip(IDirectDrawSurface7*, DWORD) { return DD_OK; }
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
	virtual HRESULT Lock(RECT*, DDSURFACEDESC2* out, DWORD, HANDLE)
	{
		*out = desc;
		return DD_OK;
	}
	virtual HRESULT Restore() { return DD_OK; }
	virtual HRESULT SetClipper(IDirectDrawClipper*) { return DD_OK; }
	virtual HRESULT Unlock(RECT*) { return DD_OK; }

private:
	DDSURFACEDESC2 desc;
	IDirectDrawSurface7* attached;
	char* pixels;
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

class Device : public Object<IDirect3DDevice7> {
public:
	Device(IDirectDrawSurface7* surface) : target(surface), numBlocks(0)
	{
		int i;

		memset(renderStates, 0, sizeof(renderStates));
		memset(stageStates, 0, sizeof(stageStates));
		memset(transforms, 0, sizeof(transforms));
		memset(lights, 0, sizeof(lights));
		memset(&viewport, 0, sizeof(viewport));
		for (i = 0; i < NUM_TRANSFORMS; i++)
			transforms[i]._11 = transforms[i]._22 = transforms[i]._33 = transforms[i]._44 = 1.0f;
		renderStates[D3DRENDERSTATE_CLIPPING] = TRUE;
		renderStates[D3DRENDERSTATE_CULLMODE] = D3DCULL_CCW;
		target->AddRef();
	}
	virtual ~Device() { target->Release(); }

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
	virtual HRESULT Clear(DWORD, D3DRECT*, DWORD, D3DCOLOR, D3DVALUE, DWORD) { return D3D_OK; }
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
	virtual HRESULT DrawPrimitive(D3DPRIMITIVETYPE, DWORD, void*, DWORD, DWORD) { return D3D_OK; }
	virtual HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE, DWORD, void*, DWORD, WORD*, DWORD, DWORD) { return D3D_OK; }
	virtual HRESULT DrawIndexedPrimitiveVB(D3DPRIMITIVETYPE, IDirect3DVertexBuffer7*, DWORD, DWORD, WORD*, DWORD, DWORD) { return D3D_OK; }

	// From the matrices come the planes round what can be seen, with the space inside on the positive side.
	virtual HRESULT ComputeSphereVisibility(D3DVECTOR* centers, D3DVALUE* radii, DWORD count, DWORD, DWORD* results)
	{
		D3DMATRIX m = Projection();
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
					results[i] |= (STATUS_UNION | STATUS_INTERSECTION) << j;
			}
		}
		return D3D_OK;
	}
	virtual HRESULT SetTexture(DWORD, IDirectDrawSurface7*) { return D3D_OK; }
	virtual HRESULT SetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE state, DWORD value)
	{
		if (stage >= NUM_STAGES || state >= NUM_STAGE_STATES)
			return DDERR_INVALIDPARAMS;
		stageStates[stage][state] = value;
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
	// The blocks only change how pixels are drawn.
	virtual HRESULT ApplyStateBlock(DWORD) { return D3D_OK; }
	virtual HRESULT CaptureStateBlock(DWORD) { return D3D_OK; }
	virtual HRESULT DeleteStateBlock(DWORD) { return D3D_OK; }
	virtual HRESULT CreateStateBlock(D3DSTATEBLOCKTYPE, DWORD* block)
	{
		*block = ++numBlocks;
		return D3D_OK;
	}

	// The point in the picture, and 1 / w.
	void Project(const float* in, float* out)
	{
		D3DMATRIX m = Projection();
		float x = in[0] * m._11 + in[1] * m._21 + in[2] * m._31 + m._41;
		float y = in[0] * m._12 + in[1] * m._22 + in[2] * m._32 + m._42;
		float z = in[0] * m._13 + in[1] * m._23 + in[2] * m._33 + m._43;
		float w = in[0] * m._14 + in[1] * m._24 + in[2] * m._34 + m._44;

		out[0] = x / w * viewport.dwWidth / 2 + viewport.dwWidth / 2 + viewport.dwX;
		out[1] = -y / w * viewport.dwHeight / 2 + viewport.dwHeight / 2 + viewport.dwY;
		out[2] = z / w * (viewport.dvMaxZ - viewport.dvMinZ) + viewport.dvMinZ;
		out[3] = 1 / w;
	}

private:
	D3DMATRIX Projection()
	{
		return Multiply(Multiply(transforms[D3DTRANSFORMSTATE_WORLD], transforms[D3DTRANSFORMSTATE_VIEW]), transforms[D3DTRANSFORMSTATE_PROJECTION]);
	}

	IDirectDrawSurface7* target;
	DWORD numBlocks;
	DWORD renderStates[NUM_RENDER_STATES];
	DWORD stageStates[NUM_STAGES][NUM_STAGE_STATES];
	D3DMATRIX transforms[NUM_TRANSFORMS];
	D3DLIGHT7 lights[NUM_LIGHTS];
	D3DVIEWPORT7 viewport;
};

static int VertexSize(DWORD format)
{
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
	if (format & D3DFVF_NORMAL)
		size += 12;
	if (format & D3DFVF_DIFFUSE)
		size += 4;
	if (format & D3DFVF_SPECULAR)
		size += 4;
	return size + ((format >> 8) & 0xf) * 8;
}

class VertexBuffer : public Object<IDirect3DVertexBuffer7> {
public:
	VertexBuffer(const D3DVERTEXBUFFERDESC& desc) : vertexSize(VertexSize(desc.dwFVF)), numVertices(desc.dwNumVertices)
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
	virtual HRESULT ProcessVertices(DWORD, DWORD to, DWORD count, IDirect3DVertexBuffer7* from, DWORD first, IDirect3DDevice7* device, DWORD)
	{
		VertexBuffer* source = (VertexBuffer*) from;
		DWORD i;

		if (to + count > numVertices || first + count > source->numVertices)
			return DDERR_INVALIDPARAMS;
		for (i = 0; i < count; i++)
			((Device*) device)->Project((float*) (source->vertices + (first + i) * source->vertexSize), (float*) (vertices + (to + i) * vertexSize));
		return D3D_OK;
	}

private:
	DWORD vertexSize;
	DWORD numVertices;
	char* vertices;
};

class Direct3D : public Object<IDirect3D7> {
public:
	virtual HRESULT EnumDevices(LPD3DENUMDEVICESCALLBACK7 callback, LPVOID context)
	{
		char description[] = "Draws nothing";
		char name[] = "Null";
		D3DDEVICEDESC7 desc;

		memset(&desc, 0, sizeof(desc));
		desc.dwDevCaps = D3DDEVCAPS_HWRASTERIZATION;
		desc.dwMinTextureWidth = desc.dwMinTextureHeight = 1;
		desc.dwMaxTextureWidth = desc.dwMaxTextureHeight = 2048;
		desc.wMaxTextureBlendStages = desc.wMaxSimultaneousTextures = NUM_STAGES;
		desc.deviceGUID = deviceId;
		callback(description, name, &desc, context);
		return D3D_OK;
	}
	virtual HRESULT CreateDevice(REFGUID, IDirectDrawSurface7* target, IDirect3DDevice7** result)
	{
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
		DDSURFACEDESC2 mode;

		memset(&mode, 0, sizeof(mode));
		mode.dwSize = sizeof(mode);
		mode.dwWidth = 640;
		mode.dwHeight = 480;
		mode.dwRefreshRate = 60;
		mode.ddpfPixelFormat = SCREEN_FORMAT;
		callback(&mode, context);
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
	virtual HRESULT SetCooperativeLevel(HWND, DWORD) { return DD_OK; }
	virtual HRESULT SetDisplayMode(DWORD, DWORD, DWORD, DWORD, DWORD) { return DD_OK; }
};

HRESULT DirectDrawCreateEx(GUID*, void** ddraw, REFIID, IUnknown*)
{
	*ddraw = (IDirectDraw7*) new DirectDraw;
	return DD_OK;
}

HRESULT DirectDrawEnumerateEx(LPDDENUMCALLBACKEX callback, LPVOID context, DWORD)
{
	char description[] = "No screen";
	char name[] = "display";

	callback(NULL, description, name, context, NULL);
	return DD_OK;
}
