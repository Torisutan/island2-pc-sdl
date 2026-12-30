// Direct3D 7 as far as the game uses it, see ddraw.h.
#ifndef COMPAT_D3D_H
#define COMPAT_D3D_H

#include <math.h>
#include <ddraw.h>

#define D3D_OK 0
#define D3DANTIALIAS_NONE 0
#define D3DBLEND_ZERO 1
#define D3DBLEND_ONE 2
#define D3DBLEND_SRCALPHA 5
#define D3DBLEND_INVSRCALPHA 6
#define D3DCLEAR_TARGET 1
#define D3DCLEAR_ZBUFFER 2
#define D3DCMP_LESSEQUAL 4
#define D3DCMP_ALWAYS 8
#define D3DCULL_NONE 1
#define D3DCULL_CCW 3
#define D3DDEVCAPS_HWRASTERIZATION 0x80000
#define D3DDP_WAIT 1
#define D3DENUMRET_OK 1
#define D3DFILL_SOLID 3
#define D3DFOG_NONE 0
#define D3DFOG_LINEAR 3
#define D3DFVF_XYZ 2
#define D3DFVF_XYZRHW 4
#define D3DFVF_XYZB1 6
#define D3DFVF_NORMAL 0x10
#define D3DFVF_DIFFUSE 0x40
#define D3DFVF_SPECULAR 0x80
#define D3DFVF_TEX1 0x100
#define D3DFVF_TEX2 0x200
#define D3DMCS_MATERIAL 0
#define D3DMCS_COLOR1 1
#define D3DMCS_COLOR2 2
#define D3DPRASTERCAPS_FOGTABLE 0x100
#define D3DPRASTERCAPS_WBUFFER 0x40000
#define D3DPT_LINELIST 2
#define D3DPT_TRIANGLELIST 4
#define D3DPT_TRIANGLEFAN 6
#define D3DPTEXTURECAPS_SQUAREONLY 0x20
#define D3DRENDERSTATE_ANTIALIAS 2
#define D3DRENDERSTATE_TEXTUREPERSPECTIVE 4
#define D3DRENDERSTATE_ZENABLE 7
#define D3DRENDERSTATE_FILLMODE 8
#define D3DRENDERSTATE_SHADEMODE 9
#define D3DRENDERSTATE_LINEPATTERN 0xa
#define D3DRENDERSTATE_ZWRITEENABLE 0xe
#define D3DRENDERSTATE_ALPHATESTENABLE 0xf
#define D3DRENDERSTATE_LASTPIXEL 0x10
#define D3DRENDERSTATE_SRCBLEND 0x13
#define D3DRENDERSTATE_DESTBLEND 0x14
#define D3DRENDERSTATE_CULLMODE 0x16
#define D3DRENDERSTATE_ZFUNC 0x17
#define D3DRENDERSTATE_ALPHAREF 0x18
#define D3DRENDERSTATE_ALPHAFUNC 0x19
#define D3DRENDERSTATE_DITHERENABLE 0x1a
#define D3DRENDERSTATE_ALPHABLENDENABLE 0x1b
#define D3DRENDERSTATE_FOGENABLE 0x1c
#define D3DRENDERSTATE_SPECULARENABLE 0x1d
#define D3DRENDERSTATE_ZVISIBLE 0x1e
#define D3DRENDERSTATE_STIPPLEDALPHA 0x21
#define D3DRENDERSTATE_FOGCOLOR 0x22
#define D3DRENDERSTATE_FOGTABLEMODE 0x23
#define D3DRENDERSTATE_FOGSTART 0x24
#define D3DRENDERSTATE_FOGEND 0x25
#define D3DRENDERSTATE_FOGDENSITY 0x26
#define D3DRENDERSTATE_EDGEANTIALIAS 0x28
#define D3DRENDERSTATE_COLORKEYENABLE 0x29
#define D3DRENDERSTATE_ZBIAS 0x2f
#define D3DRENDERSTATE_RANGEFOGENABLE 0x30
#define D3DRENDERSTATE_STENCILENABLE 0x34
#define D3DRENDERSTATE_STENCILFAIL 0x35
#define D3DRENDERSTATE_STENCILZFAIL 0x36
#define D3DRENDERSTATE_STENCILPASS 0x37
#define D3DRENDERSTATE_STENCILFUNC 0x38
#define D3DRENDERSTATE_STENCILREF 0x39
#define D3DRENDERSTATE_STENCILMASK 0x3a
#define D3DRENDERSTATE_STENCILWRITEMASK 0x3b
#define D3DRENDERSTATE_TEXTUREFACTOR 0x3c
#define D3DRENDERSTATE_WRAP0 0x80
#define D3DRENDERSTATE_WRAP1 0x81
#define D3DRENDERSTATE_WRAP2 0x82
#define D3DRENDERSTATE_WRAP3 0x83
#define D3DRENDERSTATE_WRAP4 0x84
#define D3DRENDERSTATE_WRAP5 0x85
#define D3DRENDERSTATE_WRAP6 0x86
#define D3DRENDERSTATE_WRAP7 0x87
#define D3DRENDERSTATE_CLIPPING 0x88
#define D3DRENDERSTATE_LIGHTING 0x89
#define D3DRENDERSTATE_EXTENTS 0x8a
#define D3DRENDERSTATE_AMBIENT 0x8b
#define D3DRENDERSTATE_FOGVERTEXMODE 0x8c
#define D3DRENDERSTATE_COLORVERTEX 0x8d
#define D3DRENDERSTATE_LOCALVIEWER 0x8e
#define D3DRENDERSTATE_NORMALIZENORMALS 0x8f
#define D3DRENDERSTATE_COLORKEYBLENDENABLE 0x90
#define D3DRENDERSTATE_DIFFUSEMATERIALSOURCE 0x91
#define D3DRENDERSTATE_SPECULARMATERIALSOURCE 0x92
#define D3DRENDERSTATE_AMBIENTMATERIALSOURCE 0x93
#define D3DRENDERSTATE_EMISSIVEMATERIALSOURCE 0x94
#define D3DRENDERSTATE_VERTEXBLEND 0x97
#define D3DRENDERSTATE_CLIPPLANEENABLE 0x98
#define D3DSBT_PIXELSTATE 2
#define D3DSHADE_GOURAUD 2
#define D3DSTATUS_CLIPINTERSECTIONLEFT 0x1000
#define D3DSTATUS_CLIPINTERSECTIONRIGHT 0x2000
#define D3DSTATUS_CLIPINTERSECTIONTOP 0x4000
#define D3DSTATUS_CLIPINTERSECTIONBOTTOM 0x8000
#define D3DSTATUS_CLIPINTERSECTIONFRONT 0x10000
#define D3DSTATUS_CLIPINTERSECTIONBACK 0x20000
#define D3DSTENCILOP_KEEP 1
#define D3DTA_DIFFUSE 0
#define D3DTA_CURRENT 1
#define D3DTA_TEXTURE 2
#define D3DTADDRESS_WRAP 1
#define D3DTADDRESS_CLAMP 3
#define D3DTFG_POINT 1
#define D3DTFG_LINEAR 2
#define D3DTFN_POINT 1
#define D3DTFP_NONE 1
#define D3DTOP_DISABLE 1
#define D3DTOP_SELECTARG1 2
#define D3DTOP_SELECTARG2 3
#define D3DTOP_MODULATE 4
#define D3DTOP_MODULATE4X 6
#define D3DTRANSFORMSTATE_WORLD 1
#define D3DTRANSFORMSTATE_VIEW 2
#define D3DTRANSFORMSTATE_PROJECTION 3
#define D3DTRANSFORMSTATE_TEXTURE0 0x10
#define D3DTSS_COLOROP 1
#define D3DTSS_COLORARG1 2
#define D3DTSS_COLORARG2 3
#define D3DTSS_ALPHAOP 4
#define D3DTSS_ALPHAARG1 5
#define D3DTSS_ALPHAARG2 6
#define D3DTSS_BUMPENVMAT00 7
#define D3DTSS_BUMPENVMAT01 8
#define D3DTSS_BUMPENVMAT10 9
#define D3DTSS_BUMPENVMAT11 0xa
#define D3DTSS_TEXCOORDINDEX 0xb
#define D3DTSS_ADDRESS 0xc
#define D3DTSS_ADDRESSU 0xd
#define D3DTSS_ADDRESSV 0xe
#define D3DTSS_BORDERCOLOR 0xf
#define D3DTSS_MAGFILTER 0x10
#define D3DTSS_MINFILTER 0x11
#define D3DTSS_MIPFILTER 0x12
#define D3DTSS_MIPMAPLODBIAS 0x13
#define D3DTSS_MAXMIPLEVEL 0x14
#define D3DTSS_MAXANISOTROPY 0x15
#define D3DTSS_BUMPENVLSCALE 0x16
#define D3DTSS_BUMPENVLOFFSET 0x17
#define D3DTSS_TEXTURETRANSFORMFLAGS 0x18
#define D3DTSS_TCI_CAMERASPACENORMAL 0x10000
#define D3DTTFF_DISABLE 0
#define D3DTTFF_COUNT2 2
#define D3DVBCAPS_SYSTEMMEMORY 0x800
#define D3DVBLEND_DISABLE 0
#define D3DVOP_TRANSFORM 1
#define D3DWRAPCOORD_0 1
#define D3DWRAPCOORD_1 2
#define D3DWRAPCOORD_2 4
#define D3DZB_FALSE 0
#define D3DZB_TRUE 1
#define D3DZB_USEW 2

typedef float D3DVALUE;
typedef DWORD D3DCOLOR;
typedef DWORD D3DRENDERSTATETYPE;
typedef DWORD D3DTEXTURESTAGESTATETYPE;
typedef DWORD D3DTRANSFORMSTATETYPE;
typedef DWORD D3DPRIMITIVETYPE;
typedef DWORD D3DSTATEBLOCKTYPE;

typedef struct _D3DVECTOR {
	D3DVALUE x;
	D3DVALUE y;
	D3DVALUE z;
#ifdef D3D_OVERLOADS
	_D3DVECTOR() {}
	_D3DVECTOR(D3DVALUE a, D3DVALUE b, D3DVALUE c) : x(a), y(b), z(c) {}

	_D3DVECTOR& operator/=(D3DVALUE s)
	{
		x /= s;
		y /= s;
		z /= s;
		return *this;
	}
#endif
} D3DVECTOR, *LPD3DVECTOR;

#ifdef D3D_OVERLOADS
inline D3DVECTOR operator-(const D3DVECTOR& a, const D3DVECTOR& b)
{
	return D3DVECTOR(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline D3DVECTOR operator*(D3DVALUE s, const D3DVECTOR& v)
{
	return D3DVECTOR(v.x * s, v.y * s, v.z * s);
}

inline D3DVALUE DotProduct(const D3DVECTOR& a, const D3DVECTOR& b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline D3DVALUE SquareMagnitude(const D3DVECTOR& v)
{
	return DotProduct(v, v);
}

inline D3DVALUE Magnitude(const D3DVECTOR& v)
{
	return (D3DVALUE) sqrt((double) SquareMagnitude(v));
}

inline D3DVECTOR CrossProduct(const D3DVECTOR& a, const D3DVECTOR& b)
{
	return D3DVECTOR(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
#endif

typedef struct _D3DMATRIX {
	D3DVALUE _11, _12, _13, _14;
	D3DVALUE _21, _22, _23, _24;
	D3DVALUE _31, _32, _33, _34;
	D3DVALUE _41, _42, _43, _44;
} D3DMATRIX, *LPD3DMATRIX;

typedef struct _D3DRECT {
	LONG x1;
	LONG y1;
	LONG x2;
	LONG y2;
} D3DRECT;

typedef struct _D3DCOLORVALUE {
	D3DVALUE r;
	D3DVALUE g;
	D3DVALUE b;
	D3DVALUE a;
} D3DCOLORVALUE;

typedef struct _D3DLINEPATTERN {
	WORD wRepeatFactor;
	WORD wLinePattern;
} D3DLINEPATTERN;

typedef struct _D3DVERTEX {
	D3DVALUE x;
	D3DVALUE y;
	D3DVALUE z;
	D3DVALUE nx;
	D3DVALUE ny;
	D3DVALUE nz;
	D3DVALUE tu;
	D3DVALUE tv;
} D3DVERTEX;

typedef struct _D3DTLVERTEX {
	D3DVALUE sx;
	D3DVALUE sy;
	D3DVALUE sz;
	D3DVALUE rhw;
	D3DCOLOR color;
	D3DCOLOR specular;
	D3DVALUE tu;
	D3DVALUE tv;
} D3DTLVERTEX;

typedef struct _D3DVIEWPORT2 {
	DWORD dwSize;
	DWORD dwX;
	DWORD dwY;
	DWORD dwWidth;
	DWORD dwHeight;
	D3DVALUE dvClipX;
	D3DVALUE dvClipY;
	D3DVALUE dvClipWidth;
	D3DVALUE dvClipHeight;
	D3DVALUE dvMinZ;
	D3DVALUE dvMaxZ;
} D3DVIEWPORT2;

typedef struct _D3DVIEWPORT7 {
	DWORD dwX;
	DWORD dwY;
	DWORD dwWidth;
	DWORD dwHeight;
	D3DVALUE dvMinZ;
	D3DVALUE dvMaxZ;
} D3DVIEWPORT7;

typedef enum _D3DLIGHTTYPE {
	D3DLIGHT_POINT = 1,
	D3DLIGHT_SPOT = 2,
	D3DLIGHT_DIRECTIONAL = 3
} D3DLIGHTTYPE;

typedef struct _D3DLIGHT7 {
	D3DLIGHTTYPE dltType;
	D3DCOLORVALUE dcvDiffuse;
	D3DCOLORVALUE dcvSpecular;
	D3DCOLORVALUE dcvAmbient;
	D3DVECTOR dvPosition;
	D3DVECTOR dvDirection;
	D3DVALUE dvRange;
	D3DVALUE dvFalloff;
	D3DVALUE dvAttenuation0;
	D3DVALUE dvAttenuation1;
	D3DVALUE dvAttenuation2;
	D3DVALUE dvTheta;
	D3DVALUE dvPhi;
} D3DLIGHT7;

typedef struct _D3DVERTEXBUFFERDESC {
	DWORD dwSize;
	DWORD dwCaps;
	DWORD dwFVF;
	DWORD dwNumVertices;
} D3DVERTEXBUFFERDESC;

typedef struct _D3DPrimCaps {
	DWORD dwSize;
	DWORD dwMiscCaps;
	DWORD dwRasterCaps;
	DWORD dwZCmpCaps;
	DWORD dwSrcBlendCaps;
	DWORD dwDestBlendCaps;
	DWORD dwAlphaCmpCaps;
	DWORD dwShadeCaps;
	DWORD dwTextureCaps;
	DWORD dwTextureFilterCaps;
	DWORD dwTextureBlendCaps;
	DWORD dwTextureAddressCaps;
	DWORD dwStippleWidth;
	DWORD dwStippleHeight;
} D3DPRIMCAPS;

typedef struct _D3DDeviceDesc7 {
	DWORD dwDevCaps;
	D3DPRIMCAPS dpcLineCaps;
	D3DPRIMCAPS dpcTriCaps;
	DWORD dwDeviceRenderBitDepth;
	DWORD dwDeviceZBufferBitDepth;
	DWORD dwMinTextureWidth, dwMinTextureHeight;
	DWORD dwMaxTextureWidth, dwMaxTextureHeight;
	DWORD dwMaxTextureRepeat;
	DWORD dwMaxTextureAspectRatio;
	DWORD dwMaxAnisotropy;
	D3DVALUE dvGuardBandLeft;
	D3DVALUE dvGuardBandTop;
	D3DVALUE dvGuardBandRight;
	D3DVALUE dvGuardBandBottom;
	D3DVALUE dvExtentsAdjust;
	DWORD dwStencilCaps;
	DWORD dwFVFCaps;
	DWORD dwTextureOpCaps;
	WORD wMaxTextureBlendStages;
	WORD wMaxSimultaneousTextures;
	DWORD dwMaxActiveLights;
	D3DVALUE dvMaxVertexW;
	GUID deviceGUID;
	WORD wMaxUserClipPlanes;
	WORD wMaxVertexBlendMatrices;
	DWORD dwVertexProcessingCaps;
	DWORD dwReserved1;
	DWORD dwReserved2;
	DWORD dwReserved3;
	DWORD dwReserved4;
} D3DDEVICEDESC7, *LPD3DDEVICEDESC7;

struct IDirect3DDevice7;

struct IDirect3DVertexBuffer7 : IUnknown {
	virtual HRESULT Lock(DWORD flags, void** data, DWORD* size) = 0;
	virtual HRESULT Unlock() = 0;
	virtual HRESULT ProcessVertices(DWORD operation, DWORD to, DWORD count, IDirect3DVertexBuffer7* from, DWORD first, IDirect3DDevice7* device, DWORD flags) = 0;
};

typedef HRESULT (*LPD3DENUMPIXELFORMATSCALLBACK)(LPDDPIXELFORMAT format, LPVOID context);
typedef HRESULT (*LPD3DENUMDEVICESCALLBACK7)(LPSTR description, LPSTR name, LPD3DDEVICEDESC7 desc, LPVOID context);

struct IDirect3DDevice7 : IUnknown {
	virtual HRESULT EnumTextureFormats(LPD3DENUMPIXELFORMATSCALLBACK callback, LPVOID context) = 0;
	virtual HRESULT BeginScene() = 0;
	virtual HRESULT EndScene() = 0;
	virtual HRESULT GetRenderTarget(IDirectDrawSurface7** surface) = 0;
	virtual HRESULT Clear(DWORD count, D3DRECT* rects, DWORD flags, D3DCOLOR color, D3DVALUE z, DWORD stencil) = 0;
	virtual HRESULT SetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX* matrix) = 0;
	virtual HRESULT GetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX* matrix) = 0;
	virtual HRESULT SetViewport(D3DVIEWPORT7* viewport) = 0;
	virtual HRESULT SetLight(DWORD index, D3DLIGHT7* light) = 0;
	virtual HRESULT GetLight(DWORD index, D3DLIGHT7* light) = 0;
	virtual HRESULT LightEnable(DWORD index, BOOL enable) = 0;
	virtual HRESULT SetRenderState(D3DRENDERSTATETYPE state, DWORD value) = 0;
	virtual HRESULT GetRenderState(D3DRENDERSTATETYPE state, DWORD* value) = 0;
	virtual HRESULT DrawPrimitive(D3DPRIMITIVETYPE type, DWORD format, void* vertices, DWORD count, DWORD flags) = 0;
	virtual HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE type, DWORD format, void* vertices, DWORD count, WORD* indices, DWORD numIndices, DWORD flags) = 0;
	virtual HRESULT DrawIndexedPrimitiveVB(D3DPRIMITIVETYPE type, IDirect3DVertexBuffer7* buffer, DWORD first, DWORD count, WORD* indices, DWORD numIndices, DWORD flags) = 0;
	virtual HRESULT ComputeSphereVisibility(D3DVECTOR* centers, D3DVALUE* radii, DWORD count, DWORD flags, DWORD* results) = 0;
	virtual HRESULT SetTexture(DWORD stage, IDirectDrawSurface7* surface) = 0;
	virtual HRESULT SetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE state, DWORD value) = 0;
	virtual HRESULT GetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE state, DWORD* value) = 0;
	virtual HRESULT ValidateDevice(DWORD* passes) = 0;
	virtual HRESULT ApplyStateBlock(DWORD block) = 0;
	virtual HRESULT CaptureStateBlock(DWORD block) = 0;
	virtual HRESULT DeleteStateBlock(DWORD block) = 0;
	virtual HRESULT CreateStateBlock(D3DSTATEBLOCKTYPE type, DWORD* block) = 0;
};

struct IDirect3D7 : IUnknown {
	virtual HRESULT EnumDevices(LPD3DENUMDEVICESCALLBACK7 callback, LPVOID context) = 0;
	virtual HRESULT CreateDevice(REFGUID device, IDirectDrawSurface7* target, IDirect3DDevice7** result) = 0;
	virtual HRESULT CreateVertexBuffer(D3DVERTEXBUFFERDESC* desc, IDirect3DVertexBuffer7** buffer, DWORD flags) = 0;
	virtual HRESULT EnumZBufferFormats(REFGUID device, LPD3DENUMPIXELFORMATSCALLBACK callback, LPVOID context) = 0;
};

typedef IDirect3D7* LPDIRECT3D7;
typedef IDirect3DDevice7* LPDIRECT3DDEVICE7;
typedef IDirect3DVertexBuffer7* LPDIRECT3DVERTEXBUFFER7;

extern const GUID IID_IDirect3D7;

#endif
