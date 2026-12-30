#include "compiler.h"
#include "Platform.h"
#include "TextureManager.h"

#include "Material2.h"
#include "NewFont.h"
#include "PCDBG_File.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDError.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "SDText.h"
#include "TextureBlock.h"
#include "unk00404fb0.h"
#include "unk0040a640.h"
#include "unk0040f790.h"
#include "unk00421f40.h"
#include "unk00426290.h"
#include "unset.h"

#include <stdlib.h>
#include <string.h>

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Graphics\\c_src\\TextureManager.cpp"

#define NOT_SET ((int) 0xbabababa)
#define VERTEX_FORMAT (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)

int g_unk0x008929b8 = 1;
int g_unk0x008929bc = 1;

struct sUnk0040a8f0 g_unk0x00892a28[] = {
	{ DDERR_ALREADYINITIALIZED, "The object has already been initialized. " },
	{ DDERR_BLTFASTCANTCLIP, "A DirectDrawClipper object is attached to a source surface that has passed into a call to the IDirectDrawSurface4::BltFast method. " },
	{ DDERR_CANNOTATTACHSURFACE, "A surface cannot be attached to another requested surface. " },
	{ DDERR_CANNOTDETACHSURFACE, "A surface cannot be detached from another requested surface. " },
	{ DDERR_CANTCREATEDC, "Windows can not create any more device contexts (DCs), or a DC was requested for a palette-indexed surface when the surface had no palette and the display mode was not palette-indexed (in this case DirectDraw cannot select a proper palette into the DC). " },
	{ DDERR_CANTDUPLICATE, "Primary and 3-D surfaces, or surfaces that are implicitly created, cannot be duplicated. " },
	{ DDERR_CANTLOCKSURFACE, "Access to this surface is refused because an attempt was made to lock the primary surface without DCI support. " },
	{ DDERR_CANTPAGELOCK, "An attempt to page lock a surface failed. Page lock will not work on a display-memory surface or an emulated primary surface. " },
	{ DDERR_CANTPAGEUNLOCK, "An attempt to page unlock a surface failed. Page unlock will not work on a display-memory surface or an emulated primary surface. " },
	{ DDERR_CLIPPERISUSINGHWND, "An attempt was made to set a clip list for a DirectDrawClipper object that is already monitoring a window handle. " },
	{ DDERR_COLORKEYNOTSET, "No source color key is specified for this operation. " },
	{ DDERR_CURRENTLYNOTAVAIL, "No support is currently available. " },
	{ DDERR_DCALREADYCREATED, "A device context (DC) has already been returned for this surface. Only one DC can be retrieved for each surface. " },
	{ DDERR_DEVICEDOESNTOWNSURFACE, "Surfaces created by one DirectDraw device cannot be used directly by another DirectDraw device. " },
	{ DDERR_DIRECTDRAWALREADYCREATED, "A DirectDraw object representing this driver has already been created for this process. " },
	{ DDERR_EXCEPTION, "An exception was encountered while performing the requested operation. " },
	{ DDERR_EXCLUSIVEMODEALREADYSET, "An attempt was made to set the cooperative level when it was already set to exclusive. " },
	{ DDERR_EXPIRED, "The data has expired and is therefore no longer valid. " },
	{ DDERR_GENERIC, "There is an undefined error condition. " },
	{ DDERR_HEIGHTALIGN, "The height of the provided rectangle is not a multiple of the required alignment. " },
	{ DDERR_HWNDALREADYSET, "The DirectDraw cooperative level window handle has already been set. It cannot be reset while the process has surfaces or palettes created. " },
	{ DDERR_HWNDSUBCLASSED, "DirectDraw is prevented from restoring state because the DirectDraw cooperative level window handle has been subclassed. " },
	{ DDERR_IMPLICITLYCREATED, "The surface cannot be restored because it is an implicitly created surface. " },
	{ DDERR_INCOMPATIBLEPRIMARY, "The primary surface creation request does not match with the existing primary surface. " },
	{ DDERR_INVALIDCAPS, "One or more of the capability bits passed to the callback function are incorrect. " },
	{ DDERR_INVALIDCLIPLIST, "DirectDraw does not support the provided clip list. " },
	{ DDERR_INVALIDDIRECTDRAWGUID, "The globally unique identifier (GUID) passed to the DirectDrawCreate function is not a valid DirectDraw driver identifier. " },
	{ DDERR_INVALIDMODE, "DirectDraw does not support the requested mode. " },
	{ DDERR_INVALIDOBJECT, "DirectDraw received a pointer that was an invalid DirectDraw object. " },
	{ DDERR_INVALIDPARAMS, "One or more of the parameters passed to the method are incorrect. " },
	{ DDERR_INVALIDPIXELFORMAT, "The pixel format was invalid as specified. " },
	{ DDERR_INVALIDPOSITION, "The position of the overlay on the destination is no longer legal. " },
	{ DDERR_INVALIDRECT, "The provided rectangle was invalid. " },
	{ DDERR_INVALIDSTREAM, "The specified stream contains invalid data. " },
	{ DDERR_INVALIDSURFACETYPE, "The requested operation could not be performed because the surface was of the wrong type. " },
	{ DDERR_LOCKEDSURFACES, "One or more surfaces are locked, causing the failure of the requested operation. " },
	{ DDERR_MOREDATA, "There is more data available than the specified buffer size can hold. " },
	{ DDERR_NO3D, "No 3-D hardware or emulation is present. " },
	{ DDERR_NOALPHAHW, "No alpha acceleration hardware is present or available, causing the failure of the requested operation. " },
	{ DDERR_NOBLTHW, "No blitter hardware is present. " },
	{ DDERR_NOCLIPLIST, "No clip list is available. " },
	{ DDERR_NOCLIPPERATTACHED, "No DirectDrawClipper object is attached to the surface object. " },
	{ DDERR_NOCOLORCONVHW, "The operation cannot be carried out because no color-conversion hardware is present or available. " },
	{ DDERR_NOCOLORKEY, "The surface does not currently have a color key. " },
	{ DDERR_NOCOLORKEYHW, "The operation cannot be carried out because there is no hardware support for the destination color key. " },
	{ DDERR_NOCOOPERATIVELEVELSET, "A create function is called without the IDirectDraw4::SetCooperativeLevel method being called. " },
	{ DDERR_NODC, "No DC has ever been created for this surface. " },
	{ DDERR_NODDROPSHW, "No DirectDraw raster operation (ROP) hardware is available. " },
	{ DDERR_NODIRECTDRAWHW, "Hardware-only DirectDraw object creation is not possible; the driver does not support any hardware. " },
	{ DDERR_NODIRECTDRAWSUPPORT, "DirectDraw support is not possible with the current display driver. " },
	{ DDERR_NOEMULATION, "Software emulation is not available. " },
	{ DDERR_NOEXCLUSIVEMODE, "The operation requires the application to have exclusive mode, but the application does not have exclusive mode. " },
	{ DDERR_NOFLIPHW, "Flipping visible surfaces is not supported. " },
	{ DDERR_NOFOCUSWINDOW, "An attempt was made to create or set a device window without first setting the focus window. " },
	{ DDERR_NOGDI, "No GDI is present. " },
	{ DDERR_NOHWND, "Clipper notification requires a window handle, or no window handle has been previously set as the cooperative level window handle. " },
	{ DDERR_NOMIPMAPHW, "The operation cannot be carried out because no mipmap capable texture mapping hardware is present or available. " },
	{ DDERR_NOMIRRORHW, "The operation cannot be carried out because no mirroring hardware is present or available. " },
	{ DDERR_NONONLOCALVIDMEM, "An attempt was made to allocate non-local video memory from a device that does not support non-local video memory. " },
	{ DDERR_NOOPTIMIZEHW, "The device does not support optimized surfaces. " },
	{ DDERR_NOOVERLAYDEST, "The IDirectDrawSurface4::GetOverlayPosition method is called on an overlay that the IDirectDrawSurface4::UpdateOverlay method has not been called on to establish a destination. " },
	{ DDERR_NOOVERLAYHW, "The operation cannot be carried out because no overlay hardware is present or available. " },
	{ DDERR_NOPALETTEATTACHED, "No palette object is attached to this surface. " },
	{ DDERR_NOPALETTEHW, "There is no hardware support for 16- or 256-color palettes. " },
	{ DDERR_NORASTEROPHW, "The operation cannot be carried out because no appropriate raster operation hardware is present or available. " },
	{ DDERR_NOROTATIONHW, "The operation cannot be carried out because no rotation hardware is present or available. " },
	{ DDERR_NOSTRETCHHW, "The operation cannot be carried out because there is no hardware support for stretching. " },
	{ DDERR_NOT4BITCOLOR, "The DirectDrawSurface object is not using a 4-bit color palette and the requested operation requires a 4-bit color palette. " },
	{ DDERR_NOT4BITCOLORINDEX, "The DirectDrawSurface object is not using a 4-bit color index palette and the requested operation requires a 4-bit color index palette. " },
	{ DDERR_NOT8BITCOLOR, "The DirectDrawSurface object is not using an 8-bit color palette and the requested operation requires an 8-bit color palette. " },
	{ DDERR_NOTAOVERLAYSURFACE, "An overlay component is called for a non-overlay surface. " },
	{ DDERR_NOTEXTUREHW, "The operation cannot be carried out because no texture-mapping hardware is present or available. " },
	{ DDERR_NOTFLIPPABLE, "An attempt has been made to flip a surface that cannot be flipped. " },
	{ DDERR_NOTFOUND, "The requested item was not found. " },
	{ DDERR_NOTINITIALIZED, "An attempt was made to call an interface method of a DirectDraw object created by CoCreateInstance before the object was initialized. " },
	{ DDERR_NOTLOADED, "The surface is an optimized surface, but it has not yet been allocated any memory. " },
	{ DDERR_NOTLOCKED, "An attempt is made to unlock a surface that was not locked. " },
	{ DDERR_NOTPAGELOCKED, "An attempt is made to page unlock a surface with no outstanding page locks. " },
	{ DDERR_NOTPALETTIZED, "The surface being used is not a palette-based surface. " },
	{ DDERR_NOVSYNCHW, "The operation cannot be carried out because there is no hardware support for vertical blank synchronized operations. " },
	{ DDERR_NOZBUFFERHW, "The operation to create a z-buffer in display memory or to perform a blit using a z-buffer cannot be carried out because there is no hardware support for z-buffers. " },
	{ DDERR_NOZOVERLAYHW, "The overlay surfaces cannot be z-layered based on the z-order because the hardware does not support z-ordering of overlays. " },
	{ DDERR_OUTOFCAPS, "The hardware needed for the requested operation has already been allocated. " },
	{ DDERR_OUTOFMEMORY, "DirectDraw does not have enough memory to perform the operation. " },
	{ DDERR_OUTOFVIDEOMEMORY, "DirectDraw does not have enough display memory to perform the operation. " },
	{ DDERR_OVERLAPPINGRECTS, "Operation could not be carried out because the source and destination rectangles are on the same surface and overlap each other. " },
	{ DDERR_OVERLAYCANTCLIP, "The hardware does not support clipped overlays. " },
	{ DDERR_OVERLAYCOLORKEYONLYONEACTIVE, "An attempt was made to have more than one color key active on an overlay. " },
	{ DDERR_OVERLAYNOTVISIBLE, "The IDirectDrawSurface4::GetOverlayPosition method is called on a hidden overlay. " },
	{ DDERR_PALETTEBUSY, "Access to this palette is refused because the palette is locked by another thread. " },
	{ DDERR_PRIMARYSURFACEALREADYEXISTS, "This process has already created a primary surface. " },
	{ DDERR_REGIONTOOSMALL, "The region passed to the IDirectDrawClipper::GetClipList method is too small. " },
	{ DDERR_SURFACEALREADYATTACHED, "An attempt was made to attach a surface to another surface to which it is already attached. " },
	{ DDERR_SURFACEALREADYDEPENDENT, "An attempt was made to make a surface a dependency of another surface to which it is already dependent. " },
	{ DDERR_SURFACEBUSY, "Access to the surface is refused because the surface is locked by another thread. " },
	{ DDERR_SURFACEISOBSCURED, "Access to the surface is refused because the surface is obscured. " },
	{ DDERR_SURFACELOST, "Access to the surface is refused because the surface memory is gone. Call the IDirectDrawSurface4::Restore method on this surface to restore the memory associated with it. " },
	{ DDERR_SURFACENOTATTACHED, "The requested surface is not attached. " },
	{ DDERR_TOOBIGHEIGHT, "The height requested by DirectDraw is too large. " },
	{ DDERR_TOOBIGSIZE, "The size requested by DirectDraw is too large. However, the individual height and width are valid sizes. " },
	{ DDERR_TOOBIGWIDTH, "The width requested by DirectDraw is too large. " },
	{ DDERR_UNSUPPORTED, "The operation is not supported. " },
	{ DDERR_UNSUPPORTEDFORMAT, "The pixel format requested is not supported by DirectDraw. " },
	{ DDERR_UNSUPPORTEDMASK, "The bitmask in the pixel format requested is not supported by DirectDraw. " },
	{ DDERR_UNSUPPORTEDMODE, "The display is currently in an unsupported mode. " },
	{ DDERR_VERTICALBLANKINPROGRESS, "A vertical blank is in progress. " },
	{ DDERR_VIDEONOTACTIVE, "The video port is not active. " },
	{ DDERR_WASSTILLDRAWING, "The previous blit operation that is transferring information to or from this surface is incomplete. " },
	{ DDERR_WRONGMODE, "This surface cannot be restored because it was created in a different mode. " },
	{ DDERR_XALIGN, "The provided rectangle was not horizontally aligned on a required boundary." },
	{ DD_OK, NULL },
};

int g_unk0x0089528c = -1;
int g_unk0x00895290 = -1;

int g_unk0x00979c9c;
int g_unk0x00979cac;
char g_unk0x00979cb0[128];
int g_unk0x00979d30;
char g_unk0x00979d34[128];
int g_unk0x00979db4;
int g_unk0x00979db8;
struct sUnk00421226* g_unk0x00979dbc;
int g_unk0x0097a0e8;
char g_unk0x0097a0ec[128];
int g_unk0x0097a0f0;
int g_unk0x0097a1fc;

// FUNCTION: ISLAND2 0x0040a870
void FUN_0040a870(int a)
{
	if (!a) {
		if (!g_unk0x00979c9c) {
			g_unk0x0097a0f8.FUN_0040dff0();
			g_unk0x008929bc = 0;
			g_unk0x0097a0f8.FUN_0040e0b0();
			g_unk0x00979c9c = 1;
		}
	} else {
		if (g_unk0x00979c9c) {
			g_unk0x0097a0f8.FUN_0040dff0();
			g_unk0x008929bc = 1;
			g_unk0x0097a0f8.FUN_0040e0b0();
			g_unk0x00979c9c = 0;
		}
	}
}

// FUNCTION: ISLAND2 0x0040a8e0
void FUN_0040a8e0()
{
}

// FUNCTION: ISLAND2 0x0040a8f0
void FUN_0040a8f0(HRESULT result)
{
	struct sUnk0040a8f0* p = g_unk0x00892a28;

	if (result) {
		while (result != p->unk0x00 && p->unk0x04)
			p++;
	}
}

class cUnk40a960 g_unk0x00979dc0;

// SYNTHETIC: ISLAND2 0x0040a920
// $E4
// SYNTHETIC: ISLAND2 0x0040a930
// $E1
// SYNTHETIC: ISLAND2 0x0040a940
// $E3
// SYNTHETIC: ISLAND2 0x0040a950
// $E2

// FUNCTION: ISLAND2 0x0040a960
cUnk40a960::cUnk40a960()
{
	unk0x250.unk0xb8 = NULL;
	unk0x94[0].unk0xb8 = NULL;
	unk0x94[1].unk0xb8 = NULL;
	unk0x84 = 1;
	unk0x244 = 1;
	unk0x248 = 0;
	unk0x24c = 0;
	unk0x00 = 2;
}

// FUNCTION: ISLAND2 0x0040a9a0
void cUnk40a960::FUN_0040a9a0()
{
	SAFE_RELEASE(unk0x250.unk0xb8);
	SAFE_RELEASE(unk0x94[0].unk0xb8);
	SAFE_RELEASE(unk0x94[1].unk0xb8);
}

// FUNCTION: ISLAND2 0x0040aa00
void cUnk40a960::FUN_0040aa00()
{
	if (!unk0x250.unk0xb8)
		g_unk0x0097a0f8.FUN_0040ca40("_Data\\GenericBits\\BackDrop\\LoadingScreen.tga", &unk0x250, (char) 0x80);
	if (!unk0x94[0].unk0xb8)
		g_unk0x0097a0f8.FUN_0040ca40("_Data\\GenericBits\\BackDrop\\pizza.tga", &unk0x94[0], (char) 0x80);
	if (!unk0x94[1].unk0xb8)
		g_unk0x0097a0f8.FUN_0040ca40("_Data\\GenericBits\\BackDrop\\CD.tga", &unk0x94[1], (char) 0x80);
}

// FUNCTION: ISLAND2 0x0040aa70
void cUnk40a960::FUN_0040aa70()
{
	int time = PlatformTicks();
	struct Matrix4 turnZ;
	struct Matrix4 turnY;
	struct Matrix4 turn;
	struct Vector3 corner[4];
	struct Vector3 normal;
	struct Vector3 corners[4] = {
		{ 128.0f, 0.0f, 0.0f },
		{ 0.0f, 128.0f, 0.0f },
		{ -128.0f, 0.0f, 0.0f },
		{ 0.0f, -128.0f, 0.0f },
	};
	struct Vector3 front = { 0.0f, 0.0f, 1.0f };
	DWORD cull;
	int on;
	int old;
	int colour;
	int i;
	float step;

	on = FUN_00407df0();
	FUN_00407db0(0);
	old = FUN_0040a6a0();
	FUN_0040a640(0);
	g_unk0x00979cac = (g_unk0x00976090.x2 - g_unk0x00976090.x1) / 2;
	g_unk0x0097a0e8 = (g_unk0x00976090.y2 - g_unk0x00976090.y1) / 2;
	if (unk0x90 < 0.0f)
		unk0x90 = 0;
	if (unk0x90 > 1.0f)
		unk0x90 = 1;
	colour = ((int) (255.0f - unk0x90 * 255.0f) << 24) | 0xffffff;
	if (unk0x84) {
		g_unk0x00979dbc = FUN_00421226("_data/messages/FE/English/FRONTEND.str");
		strcpy(g_unk0x00979cb0, FUN_00421888(g_unk0x00979dbc, "INSERTCD"));
		strcpy(g_unk0x00979d34, FUN_00421888(g_unk0x00979dbc, "LOADING"));
		if (!IsEnglishEdition())
			MakeLargeFontSmaller();
		FUN_004216f7(g_unk0x00979dbc);
		strcpy(g_unk0x0097a0ec, g_unk0x00979d34);
		FUN_0040b0a0(unk0x00);
		g_unk0x0097a0f8.FUN_0040ca40("_Data\\GenericBits\\BackDrop\\LoadingScreen.tga", &unk0x250, (char) 0x80);
		g_unk0x0097a0f8.FUN_0040ca40("_Data\\GenericBits\\BackDrop\\pizza.tga", &unk0x94[0], (char) 0x80);
		g_unk0x0097a0f8.FUN_0040ca40("_Data\\GenericBits\\BackDrop\\CD.tga", &unk0x94[1], (char) 0x80);
		unk0x84 = 0;
		unk0x8c = 1;
		unk0x90 = 0;
		colour = 0xffffffff;
	}
	if (unk0x8c) {
		struct sUnk0040aa70 quad[4] = {
			{ (float) g_unk0x00976090.x1, (float) g_unk0x00976090.y1, 0.0001f, 0.0001f, colour, 0.0f, 1.0f },
			{ (float) (g_unk0x00976090.x2 - 1), (float) g_unk0x00976090.y1, 0.0001f, 0.0001f, colour, 1.0f, 1.0f },
			{ (float) (g_unk0x00976090.x2 - 1), (float) (g_unk0x00976090.y2 - 1), 0.0001f, 0.0001f, colour, 1.0f, 0.0f },
			{ (float) g_unk0x00976090.x1, (float) (g_unk0x00976090.y2 - 1), 0.0001f, 0.0001f, colour, 0.0f, 0.0f },
		};

		FUN_0040a8f0(g_unk0x00976078->SetTexture(0, unk0x250.unk0xb8));
		g_unk0x0089528c = -1;
		g_unk0x00976748->FUN_004079d0(16);
		FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, VERTEX_FORMAT, quad, 4, 0));
		FUN_00421f40(&turnZ, 0, 0, unk0x248);
		FUN_00421f40(&turnY, unk0x24c, 0, 0);
		FUN_004225e5(&turn, &turnY, &turnZ);
		for (i = 0; i < 4; i++) {
			FUN_00422772(&corner[i], &turn, &corners[i]);
			quad[i].unk0x00 = corner[i].x + g_unk0x00979cac;
			quad[i].unk0x04 = corner[i].y + g_unk0x0097a0e8;
		}
		g_unk0x00976748->FUN_004079d0(16);
		FUN_00422772(&normal, &turn, &front);
		g_unk0x0089528c = -1;
		FUN_0040a8f0(g_unk0x00976078->SetTexture(0, unk0x94[normal.z > 0.0f ? 1 : 0].unk0xb8));
		FUN_0040a8f0(g_unk0x00976078->GetRenderState(D3DRENDERSTATE_CULLMODE, &cull));
		FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE));
		FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, VERTEX_FORMAT, quad, 4, 0));
		FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_CULLMODE, cull));
		if (IsEnglishEdition()) {
			FUN_0040ed70(0xffffff00, -1.0f, 1);
			FUN_0040f5e0(&g_unk0x00979db8, &g_unk0x00979db4, 1, "%s", unk0x04);
			FUN_0040ee10(g_unk0x00979cac - g_unk0x00979db8 / 2, g_unk0x00976090.y2 - 40, "%s", unk0x04);
		}
		else {
			// The German program (0x40b47d) gives pixels to a function that takes them for those of a picture 640 wide.
			char text[128];

			strcpy(text, unk0x04);
			FUN_00421cc4(0, 1, text, 1, 0, g_unk0x00979cac, g_unk0x00976090.y2 - 100, 30);
		}
		g_unk0x0097a0f0++;
		step = (time - g_unk0x00979d30) * (1.0f / 30.0f);
		g_unk0x00979d30 = time;
		unk0x248 += step * 0.05f;
		unk0x24c += step * 0.01f;
	}
	if (!IsEnglishEdition())
		FUN_004248a1();
	FUN_00407db0(on);
	FUN_0040a640(old);
}

// FUNCTION: ISLAND2 0x0040b090
int cUnk40a960::FUN_0040b090()
{
	return unk0x00;
}

// FUNCTION: ISLAND2 0x0040b0a0
void cUnk40a960::FUN_0040b0a0(int a)
{
	switch (a) {
	case 2:
		unk0x00 = 2;
		strcpy(unk0x04, g_unk0x00979d34);
		break;
	case 1:
		unk0x00 = 1;
		strcpy(unk0x04, g_unk0x00979cb0);
		break;
	}
}

// FUNCTION: ISLAND2 0x0040b0f0
cUnk40a960::~cUnk40a960()
{
}

// FUNCTION: ISLAND2 0x0040b100
void FUN_0040b100()
{
	DWORD cull;
	struct sUnk0040aa70 quad[4] = {
		{ 20.0f, 20.0f, 1.0f, 0.0001f, -1, 0.0f, 1.0f },
		{ 20.0f, 120.0f, 1.0f, 0.0001f, -1, 1.0f, 1.0f },
		{ 120.0f, 120.0f, 1.0f, 0.0001f, -1, 1.0f, 0.0f },
		{ 120.0f, 20.0f, 1.0f, 0.0001f, -1, 0.0f, 0.0f },
	};

	FUN_0040a8f0(g_unk0x00976078->SetTexture(0, g_unk0x00979dc0.unk0x250.unk0xb8));
	g_unk0x0089528c = -1;
	g_unk0x00976748->FUN_004079d0(16);
	FUN_0040a8f0(g_unk0x00976078->GetRenderState(D3DRENDERSTATE_CULLMODE, &cull));
	FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE));
	FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, VERTEX_FORMAT, quad, 4, 0));
	FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_CULLMODE, cull));
}

// FUNCTION: ISLAND2 0x0040b290
void FUN_0040b290()
{
	DWORD cull;
	struct sUnk0040aa70 quad[4] = {
		{ 120.0f, 20.0f, 1.0f, 0.0001f, -1, 0.0f, 1.0f },
		{ 120.0f, 120.0f, 1.0f, 0.0001f, -1, 1.0f, 1.0f },
		{ 220.0f, 120.0f, 1.0f, 0.0001f, -1, 1.0f, 0.0f },
		{ 220.0f, 20.0f, 1.0f, 0.0001f, -1, 0.0f, 0.0f },
	};

	FUN_0040a8f0(g_unk0x00976078->SetTexture(0, g_unk0x00979dc0.unk0x250.unk0xb8));
	g_unk0x0089528c = -1;
	g_unk0x00976748->FUN_004079d0(16);
	FUN_0040a8f0(g_unk0x00976078->GetRenderState(D3DRENDERSTATE_CULLMODE, &cull));
	FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE));
	FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, VERTEX_FORMAT, quad, 4, 0));
	FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_CULLMODE, cull));
}

class cUnk40dae0 g_unk0x0097a0f8;

// SYNTHETIC: ISLAND2 0x0040b420
// $E9
// SYNTHETIC: ISLAND2 0x0040b430
// $E6
// SYNTHETIC: ISLAND2 0x0040b440
// $E8
// SYNTHETIC: ISLAND2 0x0040b450
// $E7

// FUNCTION: ISLAND2 0x0040b460
int FUN_0040b460(int a)
{
	int found = -1;
	int i;

	for (i = 0; i < g_unk0x00976318.unk0x00; i++) {
		if (found != -1)
			break;
		switch (a) {
		case 4:
			if (g_unk0x00976318.unk0x04[i].unk0x00 == 32 && g_unk0x00976318.unk0x04[i].unk0x08 == 8
				&& g_unk0x00976318.unk0x04[i].unk0x10 == 8 && g_unk0x00976318.unk0x04[i].unk0x18 == 8
				&& g_unk0x00976318.unk0x04[i].unk0x20 == 8)
				found = i;
			break;
		case 3:
			if (g_unk0x00976318.unk0x04[i].unk0x00 == 24 && g_unk0x00976318.unk0x04[i].unk0x08 == 8
				&& g_unk0x00976318.unk0x04[i].unk0x10 == 8 && g_unk0x00976318.unk0x04[i].unk0x18 == 8)
				found = i;
			break;
		case 0:
			if (g_unk0x00976318.unk0x04[i].unk0x00 == 16 && g_unk0x00976318.unk0x04[i].unk0x08 == 5
				&& g_unk0x00976318.unk0x04[i].unk0x10 == 6 && g_unk0x00976318.unk0x04[i].unk0x18 == 5)
				found = i;
			break;
		case 1:
			if (g_unk0x00976318.unk0x04[i].unk0x00 == 16 && g_unk0x00976318.unk0x04[i].unk0x08 == 5
				&& g_unk0x00976318.unk0x04[i].unk0x10 == 5 && g_unk0x00976318.unk0x04[i].unk0x18 == 5
				&& g_unk0x00976318.unk0x04[i].unk0x20 == 1)
				found = i;
			break;
		case 2:
			if (g_unk0x00976318.unk0x04[i].unk0x00 == 16 && g_unk0x00976318.unk0x04[i].unk0x08 == 4
				&& g_unk0x00976318.unk0x04[i].unk0x10 == 4 && g_unk0x00976318.unk0x04[i].unk0x18 == 4
				&& g_unk0x00976318.unk0x04[i].unk0x20 == 4)
				found = i;
			break;
		}
	}
	return found;
}

// Unproven: the first value of inX, which is always overwritten. It leaves no code, but without it the fifth parameter is loaded elsewhere.
// FUNCTION: ISLAND2 0x0040b560
void FUN_0040b560(char* a, char* b, int c, int d, int e, int f, int g, struct sUnk0040b460* h, char* palette)
{
	unsigned char* in = (unsigned char*) a;
	unsigned char* out8 = (unsigned char*) b;
	unsigned short* out16 = (unsigned short*) b;
	unsigned int* out32 = (unsigned int*) b;
	int stepX = c / f;
	float realX = (float) c / f;
	int stepY = d / g;
	float realY = (float) d / g;
	float inX = 0.0f;
	float inY = 0.0f;
	int halfX = stepX / 2;
	int halfY = stepY / 2;
	float red;
	float green;
	float blue;
	float alpha;
	float count;
	unsigned char r8 = UNSET_CHAR;
	unsigned char g8 = UNSET_CHAR;
	unsigned char b8 = UNSET_CHAR;
	unsigned char a8 = UNSET_CHAR;
	int x;
	int y;
	int px;
	int py;
	int pos;
	int i;
	int j;

	if (stepX && stepY) {
		for (y = 0; y < d; y += stepY) {
			for (x = 0; x < c; x += stepX) {
				switch (e) {
				case 32:
					alpha = 0.0f;
					red = 0.0f;
					green = 0.0f;
					blue = 0.0f;
					if (stepX == 1) {
						if (stepY == 1) {
							pos = (y * c + x) * 4;
							red = in[pos];
							green = in[pos + 1];
							blue = in[pos + 2];
							alpha = in[pos + 3];
							count = 1.0f;
						} else {
							count = 0.0f;
							for (i = -halfY; i < halfY; i++) {
								py = y + i;
								px = x;
								if (py < 0)
									py = 0;
								if (py >= d)
									py = d - 1;
								if (px < 0)
									px = 0;
								if (px >= c)
									px = c - 1;
								pos = (py * c + px) * 4;
								red += in[pos];
								green += in[pos + 1];
								blue += in[pos + 2];
								alpha += in[pos + 3];
								count += 1.0f;
							}
						}
					} else {
						if (stepY == 1) {
							count = 0.0f;
							for (j = -halfX; j < halfX; j++) {
								py = y;
								px = x + j;
								if (py < 0)
									py = 0;
								if (py >= d)
									py = d - 1;
								if (px < 0)
									px = 0;
								if (px >= c)
									px = c - 1;
								pos = (py * c + px) * 4;
								red += in[pos];
								green += in[pos + 1];
								blue += in[pos + 2];
								alpha += in[pos + 3];
								count += 1.0f;
							}
						} else {
							count = 0.0f;
							for (i = -halfY; i < halfY; i++) {
								for (j = -halfX; j < halfX; j++) {
									py = y + i;
									px = x + j;
									if (py < 0)
										py = 0;
									if (py >= d)
										py = d - 1;
									if (px < 0)
										px = 0;
									if (px >= c)
										px = c - 1;
									pos = (py * c + px) * 4;
									red += in[pos];
									green += in[pos + 1];
									blue += in[pos + 2];
									alpha += in[pos + 3];
									count += 1.0f;
								}
							}
						}
					}
					count = 1.0f / count;
					r8 = (unsigned char) (red * count);
					g8 = (unsigned char) (green * count);
					b8 = (unsigned char) (blue * count);
					a8 = (unsigned char) (alpha * count);
					switch (h->unk0x00) {
					case 32:
						*out32 = ((b8 >> (8 - h->unk0x18)) << h->unk0x14) + ((g8 >> (8 - h->unk0x10)) << h->unk0x0c)
							+ ((r8 >> (8 - h->unk0x08)) << h->unk0x04);
						if (h->unk0x20)
							*out32 |= (a8 >> (8 - h->unk0x20)) << h->unk0x1c;
						out32++;
						break;
					case 16:
						*out16 = ((b8 >> (8 - h->unk0x18)) << h->unk0x14) + ((g8 >> (8 - h->unk0x10)) << h->unk0x0c)
							+ ((r8 >> (8 - h->unk0x08)) << h->unk0x04);
						if (h->unk0x20)
							*out16 |= (a8 >> (8 - h->unk0x20)) << h->unk0x1c;
						out16++;
						break;
					}
					break;
				// The first and the third byte change places here, but only if the size stays the same.
				case 24:
					alpha = 0.0f;
					red = 0.0f;
					green = 0.0f;
					blue = 0.0f;
					if (stepX == 1) {
						if (stepY == 1) {
							pos = (y * c + x) * 3;
							blue = in[pos];
							green = in[pos + 1];
							red = in[pos + 2];
							count = 1.0f;
						} else {
							count = 0.0f;
							for (i = -halfY; i < halfY; i++) {
								py = y + i;
								px = x;
								if (py < 0)
									py = 0;
								if (py >= d)
									py = d - 1;
								if (px < 0)
									px = 0;
								if (px >= c)
									px = c - 1;
								pos = (py * c + px) * 3;
								red += in[pos];
								green += in[pos + 1];
								blue += in[pos + 2];
								count += 1.0f;
							}
						}
					} else {
						count = 0.0f;
						if (stepY == 1) {
							for (j = -halfX; j < halfX; j++) {
								py = y;
								px = x + j;
								if (py < 0)
									py = 0;
								if (py >= d)
									py = d - 1;
								if (px < 0)
									px = 0;
								if (px >= c)
									px = c - 1;
								pos = (py * c + px) * 3;
								red += in[pos];
								green += in[pos + 1];
								blue += in[pos + 2];
								count += 1.0f;
							}
						} else {
							count = 0.0f;
							for (i = -halfY; i < halfY; i++) {
								for (j = -halfX; j < halfX; j++) {
									py = y + i;
									px = x + j;
									if (py < 0)
										py = 0;
									if (py >= d)
										py = d - 1;
									if (px < 0)
										px = 0;
									if (px >= c)
										px = c - 1;
									pos = (py * c + px) * 3;
									red += in[pos];
									green += in[pos + 1];
									blue += in[pos + 2];
									count += 1.0f;
								}
							}
						}
					}
					count = 1.0f / count;
					r8 = (unsigned char) (blue * count);
					g8 = (unsigned char) (green * count);
					b8 = (unsigned char) (red * count);
					a8 = (unsigned char) (alpha * count);
					switch (h->unk0x00) {
					case 32:
						*out32 = ((b8 >> (8 - h->unk0x18)) << h->unk0x14) + ((g8 >> (8 - h->unk0x10)) << h->unk0x0c)
							+ ((r8 >> (8 - h->unk0x08)) << h->unk0x04);
						if (h->unk0x20)
							*out32 |= (a8 >> (8 - h->unk0x20)) << h->unk0x1c;
						out32++;
						break;
					case 24:
						*out8++ = r8;
						*out8++ = g8;
						*out8++ = b8;
						break;
					case 16:
						*out16 = ((b8 >> (8 - h->unk0x18)) << h->unk0x14) + ((g8 >> (8 - h->unk0x10)) << h->unk0x0c)
							+ ((r8 >> (8 - h->unk0x08)) << h->unk0x04);
						if (h->unk0x20)
							*out16 |= (a8 >> (8 - h->unk0x20)) << h->unk0x1c;
						out16++;
						break;
					}
					break;
				}
			}
		}
	} else {
		for (y = 0; y < g; y++) {
			inX = realX * 0.5f;
			for (x = 0; x < f; x++) {
				pos = (int) inY * c + (int) inX;
				switch (e) {
				case 32:
					b8 = in[pos * 4];
					g8 = in[pos * 4 + 1];
					r8 = in[pos * 4 + 2];
					a8 = in[pos * 4 + 3];
					break;
				case 24:
					b8 = in[pos * 3];
					g8 = in[pos * 3 + 1];
					r8 = in[pos * 3 + 2];
					a8 = 255;
					break;
				}
				switch (h->unk0x00) {
				case 32:
					*out32 = ((b8 >> (8 - h->unk0x18)) << h->unk0x14) + ((g8 >> (8 - h->unk0x10)) << h->unk0x0c)
						+ ((r8 >> (8 - h->unk0x08)) << h->unk0x04);
					if (h->unk0x20)
						*out32 |= (a8 >> (8 - h->unk0x20)) << h->unk0x1c;
					out32++;
					break;
				case 24:
					*out8++ = b8;
					*out8++ = g8;
					*out8++ = r8;
					break;
				case 16:
					out8 += 2;
					break;
				}
				inX += realX;
			}
			inY += realY;
		}
	}
}

// FUNCTION: ISLAND2 0x0040c010
HRESULT CALLBACK FUN_0040c010(LPDIRECTDRAWSURFACE7 surface, LPDDSURFACEDESC2 desc, LPVOID context)
{
	struct sUnk0040c010* p = (struct sUnk0040c010*) context;
	DDSURFACEDESC2 lock;

	memset(&lock, 0, sizeof(lock));
	lock.dwSize = sizeof(lock);
	FUN_0040a8f0(surface->Lock(NULL, &lock, DDLOCK_WAIT, NULL));
	FUN_0040b560(p->unk0x10, (char*) lock.lpSurface, p->unk0x04, p->unk0x08, 32, desc->dwWidth, desc->dwHeight, p->unk0x00, p->unk0x0c);
	FUN_0040a8f0(surface->Unlock(NULL));
	FUN_0040a8f0(surface->EnumAttachedSurfaces(p, FUN_0040c010));
	return DDENUMRET_OK;
}

// FUNCTION: ISLAND2 0x0040c0c0
void FUN_0040c0c0(struct sUnk0040c0c0* a, char** b, char* c)
{
	char* pixels;
	struct sUnk0040b460 format;
	int width = a->unk0x0e;
	int height = a->unk0x10;
	char* old = *b;

	if ((unsigned int) a->unk0x0e > g_unk0x009760a0.dwMaxTextureWidth)
		width = g_unk0x009760a0.dwMaxTextureWidth;
	if ((unsigned int) a->unk0x10 > g_unk0x009760a0.dwMaxTextureHeight)
		height = g_unk0x009760a0.dwMaxTextureHeight;
	if ((unsigned int) a->unk0x0e < g_unk0x009760a0.dwMinTextureWidth)
		width = g_unk0x009760a0.dwMinTextureWidth;
	if ((unsigned int) a->unk0x10 < g_unk0x009760a0.dwMinTextureHeight)
		height = g_unk0x009760a0.dwMinTextureHeight;
	if (width != a->unk0x0e || height != a->unk0x10) {
		pixels = (char*) FUN_0041c028((a->unk0x12 >> 3) * height * width, 1, FILE_NAME, 520);
		switch (a->unk0x12) {
		case 32:
			format.unk0x1c = 24;
			format.unk0x20 = 8;
			format.unk0x08 = 8;
			format.unk0x10 = 8;
			format.unk0x18 = 8;
			format.unk0x04 = 16;
			format.unk0x0c = 8;
			format.unk0x14 = 0;
			format.unk0x00 = 32;
			break;
		case 24:
			format.unk0x20 = 0;
			format.unk0x08 = 8;
			format.unk0x10 = 8;
			format.unk0x18 = 8;
			format.unk0x1c = 0;
			format.unk0x04 = 16;
			format.unk0x0c = 8;
			format.unk0x14 = 0;
			format.unk0x00 = 24;
			break;
		}
		FUN_0040b560(old, pixels, a->unk0x0e, a->unk0x10, a->unk0x12, width, height, &format, c);
		FUN_0041c050(old);
		*b = pixels;
		a->unk0x0e = width;
		a->unk0x10 = height;
	}
}

// FUNCTION: ISLAND2 0x0040c210
int FUN_0040c210(unsigned char* a, int b, int c)
{
	int same = 1;
	int count = 0;

	if (b == 3) {
		int i;
		char red = a[0];
		char green = a[1];
		char blue = a[2];

		for (i = 1; i < c && same && count < 127; i++) {
			if (red == a[i * 3] && green == a[i * 3 + 1] && blue == a[i * 3 + 2])
				count++;
			else
				same = 0;
		}
		return count;
	} else {
		int i;
		int first = *(int*) a;

		for (i = 1; i < c && same && count < 127; i++) {
			if (first == ((int*) a)[i])
				count++;
			else
				same = 0;
		}
		return count;
	}
}

// FUNCTION: ISLAND2 0x0040c2d0
char* FUN_0040c2d0(struct sUnk0040c0c0* a, char* b, int* c)
{
	int size = a->unk0x12 >> 3;
	unsigned char count = 0;
	unsigned char run;
	char name[128];
	char* out;
	char* line;
	char* row;
	char* p;
	FILE* fp;
	int x;
	int y;

	if (a->unk0x02 & 8)
		return NULL;
	out = (char*) FUN_0041c028((a->unk0x10 * size + 1) * a->unk0x0e, 1, FILE_NAME, 596);
	line = (char*) FUN_0041c028(a->unk0x0e * size + 1, 1, FILE_NAME, 597);
	p = out;
	for (y = 0; y < a->unk0x10; y++) {
		x = 0;
		row = b + a->unk0x0e * y * size;
		while (x < a->unk0x0e) {
			run = FUN_0040c210((unsigned char*) row + x, size, a->unk0x0e - x);
			if (run) {
				if (count) {
					*p++ = count;
					memcpy(p, line, count * size);
					count = 0;
				}
				run |= 0x80;
				*p = run;
				if (size == 3) {
					p[1] = row[x];
					p[2] = row[x + 1];
					p[3] = row[x + 2];
					p += 4;
					x += (run & 0x7f) + 1;
				} else {
					p[1] = row[x];
					p[2] = row[x + 1];
					p[3] = row[x + 2];
					p[4] = row[x + 3];
					p += 5;
					x += (run & 0x7f) + 1;
				}
			} else {
				if (size == 3) {
					line[count * 3] = row[x * 3];
					line[count * 3 + 1] = row[x * 3 + 1];
					line[count * 3 + 2] = row[x * 3 + 2];
					count++;
					x++;
				} else {
					line[count * 4] = row[x * 4];
					line[count * 4 + 1] = row[x * 4 + 1];
					line[count * 4 + 2] = row[x * 4 + 2];
					line[count * 4 + 3] = row[x * 4 + 3];
					count++;
					x++;
				}
				if (count == a->unk0x0e) {
					*p++ = count;
					memcpy(p, line, count * size);
					count = 0;
				}
			}
		}
	}
	a->unk0x02 |= 8;
	FUN_0041c050(line);
	*c = p - out;
	sprintf(name, "c:\\testdata\\%d.tga", g_unk0x0097a1fc);
	g_unk0x0097a1fc++;
	fp = PlatformOpen(name, "wb");
	fwrite(&a->unk0x00, 1, sizeof(a->unk0x00), fp);
	fwrite(&a->unk0x01, 1, sizeof(a->unk0x01), fp);
	fwrite(&a->unk0x02, 1, sizeof(a->unk0x02), fp);
	fwrite(&a->unk0x04, 1, sizeof(a->unk0x04), fp);
	fwrite(&a->unk0x06, 1, sizeof(a->unk0x06), fp);
	fwrite(&a->unk0x08, 1, sizeof(a->unk0x08), fp);
	fwrite(&a->unk0x0a, 1, sizeof(a->unk0x0a), fp);
	fwrite(&a->unk0x0c, 1, sizeof(a->unk0x0c), fp);
	fwrite(&a->unk0x0e, 1, sizeof(a->unk0x0e), fp);
	fwrite(&a->unk0x10, 1, sizeof(a->unk0x10), fp);
	fwrite(&a->unk0x12, 1, sizeof(a->unk0x12), fp);
	fwrite(&a->unk0x13, 1, sizeof(a->unk0x13), fp);
	fwrite(out, 1, *c, fp);
	fclose(fp);
	return out;
}

// FUNCTION: ISLAND2 0x0040c650
void FUN_0040c650(struct sUnk0040c0c0* a, char* b, char* c, int d)
{
	int bytes = a->unk0x12 >> 3;
	int size = a->unk0x10 * a->unk0x0e * bytes;
	int done = 0;
	char* in = c;
	char* out = b;
	int n;
	int i;

	while (done < size) {
		if (*in & 0x80) {
			n = (*in & 0x7f) + 1;
			in++;
			if (bytes == 4) {
				int colour = 0;

				memcpy(&colour, in, 4);
				for (i = 0; i < n; i++) {
					memcpy(out, &colour, 4);
					out += 4;
					done += 4;
				}
				in += 4;
			} else {
				int colour = 0;
				char red;
				char green;

				memcpy(&colour, in, 3);
				red = colour >> 16;
				green = colour >> 8;
				for (i = 0; i < n; i++) {
					*out++ = colour;
					*out++ = green;
					*out++ = red;
					done += 3;
				}
				in += bytes;
			}
		} else {
			n = (unsigned char) *in + 1;
			in++;
			n *= bytes;
			memcpy(out, in, n);
			in += n;
			out += n;
			done += n;
		}
	}
}

// FUNCTION: ISLAND2 0x0040c760
char FUN_0040c760(char* a, class cUnk887040* b)
{
	unsigned char head;
	char pixel[4];
	FILE* fp;
	int count;
	int i;
	int j;

	fp = PlatformOpen(a, "rb");
	if (!fp)
		return 0;
	fread(&b->unk0x04.unk0x00, 1, sizeof(b->unk0x04.unk0x00), fp);
	fread(&b->unk0x04.unk0x01, 1, sizeof(b->unk0x04.unk0x01), fp);
	fread(&b->unk0x04.unk0x02, 1, sizeof(b->unk0x04.unk0x02), fp);
	fread(&b->unk0x04.unk0x04, 1, sizeof(b->unk0x04.unk0x04), fp);
	fread(&b->unk0x04.unk0x06, 1, sizeof(b->unk0x04.unk0x06), fp);
	fread(&b->unk0x04.unk0x08, 1, sizeof(b->unk0x04.unk0x08), fp);
	fread(&b->unk0x04.unk0x0a, 1, sizeof(b->unk0x04.unk0x0a), fp);
	fread(&b->unk0x04.unk0x0c, 1, sizeof(b->unk0x04.unk0x0c), fp);
	fread(&b->unk0x04.unk0x0e, 1, sizeof(b->unk0x04.unk0x0e), fp);
	fread(&b->unk0x04.unk0x10, 1, sizeof(b->unk0x04.unk0x10), fp);
	fread(&b->unk0x04.unk0x12, 1, sizeof(b->unk0x04.unk0x12), fp);
	fread(&b->unk0x04.unk0x13, 1, sizeof(b->unk0x04.unk0x13), fp);
	fseek(fp, b->unk0x04.unk0x00, SEEK_CUR);
	b->unk0x04.unk0x00 = 0;
	if (b->unk0x04.unk0x01) {
		b->unk0x1c = new (FILE_NAME, 773) char[(b->unk0x04.unk0x08 >> 3) * b->unk0x04.unk0x06];
		fread(b->unk0x1c, b->unk0x04.unk0x08 >> 3, b->unk0x04.unk0x06, fp);
	}
	b->unk0x18 = new (FILE_NAME, 777) char[(b->unk0x04.unk0x12 >> 3) * b->unk0x04.unk0x10 * b->unk0x04.unk0x0e];
	if (b->unk0x04.unk0x02 & 8) {
		b->unk0x04.unk0x02 &= 7;
		count = 0;
		while (count < (b->unk0x04.unk0x12 >> 3) * b->unk0x04.unk0x10 * b->unk0x04.unk0x0e) {
			fread(&head, 1, sizeof(head), fp);
			if (head & 0x80) {
				head = (head & 0x7f) + 1;
				fread(pixel, 1, b->unk0x04.unk0x12 >> 3, fp);
				for (i = 0; i < head; i++) {
					for (j = 0; j < b->unk0x04.unk0x12 >> 3; j++)
						b->unk0x18[count++] = pixel[j];
				}
			} else {
				head++;
				for (i = 0; i < head; i++) {
					fread(pixel, 1, b->unk0x04.unk0x12 >> 3, fp);
					for (j = 0; j < b->unk0x04.unk0x12 >> 3; j++)
						b->unk0x18[count++] = pixel[j];
				}
			}
		}
	} else {
		fread(b->unk0x18, b->unk0x04.unk0x10 * b->unk0x04.unk0x0e, b->unk0x04.unk0x12 >> 3, fp);
	}
	fclose(fp);
	return 1;
}

// Unproven: the empty if. The registers show a test between reading the format and the last call of FUN_0040b560; what it tested is lost.
// FUNCTION: ISLAND2 0x0040ca40
void cUnk40dae0::FUN_0040ca40(const char* a, struct sUnk0040ca40* b, char c)
{
	struct sUnk0040c0c0 head;
	DDSURFACEDESC2 desc;
	char text[128];
	char* data;
	char* palette = NULL;
	char* out;
	char* p;
	FILE* fp;
	unsigned char alpha;
	int mode = 0;
	int first = UNSET_INT;
	int second = UNSET_INT;
	int format;
	int width;
	int height;
	int shortest;
	int x;
	int y;
	DWORD newWidth;
	DWORD newHeight;
	struct sUnk0040b460* target;

	fp = FUN_0041db33(a, "rb", FILE_NAME, 841);
	if (!fp) {
		if (!FUN_0040d4c0(a, b, c))
			b->unk0x00 = 0;
		return;
	}
	b->unk0xd4 = NULL;
	strcpy(b->unk0x04, a);
	FUN_0041d640(&head.unk0x00, 1, sizeof(head.unk0x00), fp);
	FUN_0041d640(&head.unk0x01, 1, sizeof(head.unk0x01), fp);
	FUN_0041d640(&head.unk0x02, 1, sizeof(head.unk0x02), fp);
	FUN_0041d640(&head.unk0x04, 1, sizeof(head.unk0x04), fp);
	FUN_0041d640(&head.unk0x06, 1, sizeof(head.unk0x06), fp);
	FUN_0041d640(&head.unk0x08, 1, sizeof(head.unk0x08), fp);
	FUN_0041d640(&head.unk0x0a, 1, sizeof(head.unk0x0a), fp);
	FUN_0041d640(&head.unk0x0c, 1, sizeof(head.unk0x0c), fp);
	FUN_0041d640(&head.unk0x0e, 1, sizeof(head.unk0x0e), fp);
	FUN_0041d640(&head.unk0x10, 1, sizeof(head.unk0x10), fp);
	FUN_0041d640(&head.unk0x12, 1, sizeof(head.unk0x12), fp);
	FUN_0041d640(&head.unk0x13, 1, sizeof(head.unk0x13), fp);
	if (head.unk0x06 && head.unk0x08) {
		palette = (char*) FUN_0041c028(head.unk0x06 * 3, 1, FILE_NAME, 870);
		FUN_0041d640(palette, 1, head.unk0x06, fp);
	}
	data = (char*) FUN_0041c028((head.unk0x12 >> 3) * head.unk0x10 * head.unk0x0e, 1, FILE_NAME, 873);
	if (!(head.unk0x02 & 8)) {
		FUN_0041d640(data, (head.unk0x12 >> 3) * head.unk0x10 * head.unk0x0e, 1, fp);
	} else {
		int start = FUN_0041d901(fp);
		int size;
		char* packed;

		FUN_0041d994(fp, 0, SEEK_END);
		size = FUN_0041d901(fp);
		FUN_0041d994(fp, start, SEEK_SET);
		size -= start;
		packed = (char*) FUN_0041c028(size + 1, 1, FILE_NAME, 886);
		FUN_0041d640(packed, 1, size, fp);

		class cUnk887040 image;

		FUN_0040c650(&head, data, packed, size);
		FUN_0041c050(packed);
	}
	FUN_0041dbd9(fp, FILE_NAME, 893);
	FUN_0040c0c0(&head, &data, palette);
	out = (char*) FUN_0041c028(head.unk0x10 * head.unk0x0e * 4, 1, FILE_NAME, 897);
	width = head.unk0x0e;
	b->unk0xa0 = width;
	height = head.unk0x10;
	b->unk0xa4 = height;
	p = data;
	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			alpha = 0;
			switch (head.unk0x12) {
			case 32:
				alpha = p[3];
				p += 4;
				break;
			case 24:
				alpha = 0;
				p += 3;
				break;
			case 8:
				if (!palette) {
					sprintf(text, "Texture Loader: Texture %s has unsupported format", b->unk0x04);
					OutputDebugString(text);
				} else {
					alpha = 0;
				}
				p++;
				break;
			}
			switch (mode) {
			case 1:
				if (first != alpha) {
					second = alpha;
					mode = 2;
				}
				FALLTHROUGH;
			case 2:
				if (first != alpha && second != alpha)
					mode++;
				break;
			case 0:
				first = alpha;
				mode = 1;
				break;
			}
		}
	}
	if (mode == 1) {
		if (first != 0 && first != 255)
			mode = 3;
		else
			mode = 2;
	}
	switch (mode) {
	default:
		format = FUN_0040b460(4);
		if (format == -1) {
			format = FUN_0040b460(2);
			if (format == -1) {
				format = FUN_0040b460(1);
				if (format == -1) {
					sprintf(text, "Texture Loader: Cannot resolve texture format for %s", b->unk0x04);
					OutputDebugString(text);
					OutputDebugString("Using format 0 and hoping for the best!!!");
					format = 0;
				}
			}
		}
		break;
	case 2:
		format = FUN_0040b460(4);
		if (format == -1) {
			format = FUN_0040b460(1);
			if (format == -1) {
				sprintf(text, "Texture Loader: Cannot resolve texture format for %s", b->unk0x04);
				OutputDebugString(text);
				OutputDebugString("Using format 0 and hoping for the best!!!");
				format = 0;
			}
		}
		break;
	case 1:
		format = FUN_0040b460(3);
		if (format == -1) {
			format = FUN_0040b460(0);
			if (format == -1) {
				sprintf(text, "Texture Loader: Cannot resolve texture format for %s", b->unk0x04);
				OutputDebugString(text);
				OutputDebugString("Using format 0 and hoping for the best!!!");
				format = 0;
			}
		}
		break;
	}
	b->unk0xb4 = mode > 1;
	b->unk0xd0 = &g_unk0x00976318.unk0x04[format];
	p = data;
	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			switch (head.unk0x12) {
			case 32:
				out[(y * width + x) * 4 + 2] = p[0];
				out[(y * width + x) * 4 + 1] = p[1];
				out[(y * width + x) * 4] = p[2];
				out[(y * width + x) * 4 + 3] = p[3];
				p += 4;
				break;
			case 24:
				out[(y * width + x) * 4 + 2] = p[0];
				out[(y * width + x) * 4 + 1] = p[1];
				out[(y * width + x) * 4] = p[2];
				out[(y * width + x) * 4 + 3] = (char) 255;
				p += 3;
				break;
			case 8:
				out[(y * width + x) * 4] = palette[(unsigned char) *p * 3];
				out[(y * width + x) * 4 + 1] = palette[(unsigned char) *p * 3 + 1];
				out[(y * width + x) * 4 + 2] = palette[(unsigned char) *p++ * 3 + 2];
				out[(y * width + x) * 4 + 3] = 0;
				break;
			}
		}
	}
	shortest = width;
	if (shortest > height)
		shortest = height;
	while (shortest)
		shortest >>= 1;
	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	if (!g_unk0x008929bc && !(c & 0x80)) {
		newWidth = width / 2;
		newHeight = height / 2;
		if (newHeight > g_unk0x009760a0.dwMaxTextureHeight)
			newHeight = g_unk0x009760a0.dwMaxTextureHeight;
		if (newWidth < g_unk0x009760a0.dwMinTextureWidth)
			newWidth = g_unk0x009760a0.dwMinTextureWidth;
	} else {
		newWidth = width;
		newHeight = height;
	}
	if (g_unk0x009760a0.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY) {
		while (newWidth != newHeight) {
			if ((int) newWidth > (int) newHeight)
				newWidth = (int) newWidth / 2;
			else
				newHeight = (int) newHeight / 2;
		}
		if (newHeight > g_unk0x009760a0.dwMaxTextureHeight)
			newHeight = g_unk0x009760a0.dwMaxTextureHeight;
		if (newWidth < g_unk0x009760a0.dwMinTextureWidth)
			newWidth = g_unk0x009760a0.dwMinTextureWidth;
	}
	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
	desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
	desc.ddsCaps.dwCaps2 = DDSCAPS2_TEXTUREMANAGE;
	desc.dwWidth = newWidth;
	desc.dwHeight = newHeight;
	desc.ddpfPixelFormat = b->unk0xd0->unk0x24;
	FUN_0040a8f0(g_unk0x00976070->CreateSurface(&desc, &b->unk0xb8, NULL));
	desc.dwSize = sizeof(desc);
	FUN_0040a8f0(b->unk0xb8->Lock(NULL, &desc, DDLOCK_WAIT, NULL));
	target = b->unk0xd0;
	if (!target) {
	}
	FUN_0040b560(out, (char*) desc.lpSurface, width, height, 32, newWidth, newHeight, target, palette);
	b->unk0xa0 = newWidth;
	b->unk0xa4 = newHeight;
	FUN_0040a8f0(b->unk0xb8->Unlock(NULL));
	if (palette)
		FUN_0041c050(palette);
	FUN_0041c050(data);
	FUN_0041c050(out);
	b->unk0x00 = 1;
	if (c & 1)
		b->unk0x88 = D3DTADDRESS_WRAP;
	else
		b->unk0x88 = D3DTADDRESS_CLAMP;
	if (c & 2)
		b->unk0x8c = D3DTADDRESS_WRAP;
	else
		b->unk0x8c = D3DTADDRESS_CLAMP;
	b->unk0x84 = c;
}

// SYNTHETIC: ISLAND2 0x0040d2a0 SYMBOL
// ??1cUnk887040@@UAE@XZ

// SYNTHETIC: ISLAND2 0x0040d2d0
// cUnk887040::`scalar deleting destructor'

// FUNCTION: ISLAND2 0x0040d310
void cUnk40dae0::FUN_0040d310(struct sUnk0040ca40* a)
{
	int step = (int) a->unk0xd4->unk0x20;

	if (a->unk0xd4->unk0x28 == 2 && step == a->unk0xd4->unk0x24)
		return;
	a->unk0xd4->unk0x2c.dwSize = sizeof(DDSURFACEDESC2);
	FUN_0040a8f0(a->unk0xb8->Lock(NULL, &a->unk0xd4->unk0x2c, DDLOCK_WAIT, NULL));
	memcpy(a->unk0xd4->unk0x2c.lpSurface, a->unk0xd4->unk0x14[a->unk0xd4->unk0x1c[step]], a->unk0xd4->unk0x10);
	FUN_0040a8f0(a->unk0xb8->Unlock(NULL));
	a->unk0xd4->unk0x24 = step;
	if (a->unk0xd4->unk0x28 != 2) {
		a->unk0xd4->unk0x20 += g_unk0x008a0850;
		if (a->unk0xd4->unk0x20 >= a->unk0xd4->unk0x18) {
			if (!a->unk0xd4->unk0x28) {
				a->unk0xd4->unk0x20 = 0.0f;
			} else {
				a->unk0xd4->unk0x20 = a->unk0xd4->unk0x18 - 1.0f;
				a->unk0xd4->unk0x28 = 2;
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0040d420
void cUnk40dae0::FUN_0040d420()
{
	int i;

	for (i = 0; i < unk0x10; i++) {
		if (unk0x14[i].unk0xd4)
			FUN_0040d310(&unk0x14[i]);
	}
}

// FUNCTION: ISLAND2 0x0040d460
void cUnk40dae0::FUN_0040d460(int a, int b, int c, int d)
{
	int texture = unk0x1c[a]->unk0x08[b];

	if (unk0x14[texture].unk0xd4) {
		if (c >= 0 && c <= 2)
			unk0x14[texture].unk0xd4->unk0x28 = c;
		if (d >= 0 && d < unk0x14[texture].unk0xd4->unk0x18)
			unk0x14[texture].unk0xd4->unk0x20 = d;
	}
}

// FUNCTION: ISLAND2 0x0040d4c0
char cUnk40dae0::FUN_0040d4c0(const char* a, struct sUnk0040ca40* b, char c)
{
	char name[256];
	char text[128];
	char tag[4];
	FILE* fp;
	char* pixels;
	char* p;
	char swap;
	int size;
	int bytes;
	int format;
	int i;
	int j;

	strcpy(name, a);
	strcpy(&name[strlen(name) - 3], "wib");
	fp = FUN_0041db33(name, "rb", FILE_NAME, 1221);
	if (!fp) {
		SDERROR_ASSERT(0, FILE_NAME, 1224, ("Cant Find Texture %s", a));
		return 0;
	}
	strcpy(b->unk0x04, name);
	b->unk0xd4 = (struct sUnk0040d4c0*) FUN_0041c028(sizeof(struct sUnk0040d4c0), 1, FILE_NAME, 1229);
	FUN_0041d640(tag, 1, sizeof(tag), fp);
	if (memcmp(tag, "WIBF", 4) != 0) {
		FUN_0041dbd9(fp, FILE_NAME, 1234);
		return 0;
	}
	FUN_0041d640(&b->unk0xd4->unk0x18, sizeof(int), 1, fp);
	b->unk0xd4->unk0x1c = (int*) FUN_0041c028(b->unk0xd4->unk0x18 * sizeof(int), 1, FILE_NAME, 1239);
	FUN_0041d640(b->unk0xd4->unk0x1c, sizeof(int), b->unk0xd4->unk0x18, fp);
	FUN_0041d640(tag, 1, sizeof(tag), fp);
	if (memcmp(tag, "WIBT", 4) != 0) {
		FUN_0041dbd9(fp, FILE_NAME, 1245);
		return 0;
	}
	FUN_0041d640(b->unk0xd4, sizeof(int), 4, fp);
	b->unk0xd4->unk0x14 = (char**) FUN_0041c028(b->unk0xd4->unk0x0c * sizeof(char*), 1, FILE_NAME, 1250);
	size = b->unk0xd4->unk0x00 * b->unk0xd4->unk0x04;
	switch (b->unk0xd4->unk0x08) {
	default:
		bytes = 4;
		format = FUN_0040b460(4);
		if (format == -1) {
			format = FUN_0040b460(2);
			if (format == -1) {
				format = FUN_0040b460(1);
				if (format == -1) {
					sprintf(text, "Wib Loader: Cannot resolve texture format for %s", b->unk0x04);
					OutputDebugString(text);
					OutputDebugString("Using format 0 and hoping for the best!!!");
					format = 0;
				}
			}
		}
		break;
	case 1:
		bytes = 4;
		format = FUN_0040b460(4);
		if (format == -1) {
			format = FUN_0040b460(1);
			if (format == -1) {
				sprintf(text, "Wib Loader: Cannot resolve texture format for %s", b->unk0x04);
				OutputDebugString(text);
				OutputDebugString("Using format 0 and hoping for the best!!!");
				format = 0;
			}
		}
		break;
	case 0:
		bytes = 3;
		format = FUN_0040b460(3);
		if (format == -1) {
			format = FUN_0040b460(0);
			if (format == -1) {
				sprintf(text, "Wib Loader: Cannot resolve texture format for %s", b->unk0x04);
				OutputDebugString(text);
				OutputDebugString("Using format 0 and hoping for the best!!!");
				format = 0;
			}
		}
		break;
	}
	b->unk0xb4 = b->unk0xd4->unk0x08 > 0;
	b->unk0xd0 = &g_unk0x00976318.unk0x04[format];
	memset(&b->unk0xd4->unk0x2c, 0, sizeof(b->unk0xd4->unk0x2c));
	b->unk0xd4->unk0x2c.dwSize = sizeof(b->unk0xd4->unk0x2c);
	b->unk0xd4->unk0x2c.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
	b->unk0xd4->unk0x2c.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
	b->unk0xd4->unk0x2c.ddsCaps.dwCaps2 = DDSCAPS2_HINTDYNAMIC | DDSCAPS2_TEXTUREMANAGE;
	b->unk0xd4->unk0x2c.dwWidth = b->unk0xd4->unk0x00;
	b->unk0xd4->unk0x2c.dwHeight = b->unk0xd4->unk0x04;
	b->unk0xd4->unk0x2c.ddpfPixelFormat = b->unk0xd0->unk0x24;
	FUN_0040a8f0(g_unk0x00976070->CreateSurface(&b->unk0xd4->unk0x2c, &b->unk0xb8, NULL));
	pixels = (char*) FUN_0041c028(bytes * size, 1, FILE_NAME, 1319);
	for (i = 0; i < b->unk0xd4->unk0x0c; i++) {
		FUN_0041d640(pixels, bytes, size, fp);
		p = pixels;
		for (j = 0; j < size; j++) {
			swap = p[0];
			p[0] = p[2];
			p[2] = swap;
			p += bytes;
		}
		b->unk0xd4->unk0x14[i] = (char*) FUN_0041c028((b->unk0xd0->unk0x00 >> 3) * size, 1, FILE_NAME, 1333);
		FUN_0040b560(pixels, b->unk0xd4->unk0x14[i], b->unk0xd4->unk0x00, b->unk0xd4->unk0x04, bytes * 8, b->unk0xd4->unk0x00, b->unk0xd4->unk0x04, b->unk0xd0, NULL);
	}
	FUN_0041c050(pixels);
	FUN_0041dbd9(fp, FILE_NAME, 1343);
	b->unk0xd4->unk0x20 = 0.0f;
	b->unk0xd4->unk0x24 = -1;
	b->unk0xd4->unk0x28 = 0;
	b->unk0xd4->unk0x10 = (b->unk0xd0->unk0x00 >> 3) * size;
	b->unk0xa0 = b->unk0xd4->unk0x00;
	b->unk0xa4 = b->unk0xd4->unk0x04;
	b->unk0x00 = 1;
	if (c & 1)
		b->unk0x88 = D3DTADDRESS_WRAP;
	else
		b->unk0x88 = D3DTADDRESS_CLAMP;
	if (c & 2)
		b->unk0x8c = D3DTADDRESS_WRAP;
	else
		b->unk0x8c = D3DTADDRESS_CLAMP;
	b->unk0x84 = c;
	FUN_0040d310(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0040da40
void cUnk40dae0::FUN_0040da40()
{
	int i;

	for (i = 0; i < unk0x18; i++) {
		if (unk0x1c[i])
			delete unk0x1c[i];
	}
	for (i = 0; i < unk0x08; i++) {
		if (unk0x0c[i])
			delete unk0x0c[i];
	}
	FUN_0041c050(unk0x1c);
	FUN_0040dff0();
	FUN_0041c050(unk0x14);
	unk0x1c = NULL;
	unk0x08 = 0;
	unk0x0c = NULL;
	unk0x18 = 0;
	unk0x10 = 0;
	unk0x14 = NULL;
	unk0x00 = 0;
	g_unk0x0089528c = -1;
}

// FUNCTION: ISLAND2 0x0040dae0
cUnk40dae0::cUnk40dae0()
{
	unk0x0c = NULL;
	unk0x08 = 0;
	unk0x1c = NULL;
	unk0x18 = 0;
	unk0x10 = 0;
	unk0x14 = NULL;
}

// FUNCTION: ISLAND2 0x0040db00
cUnk40dae0::~cUnk40dae0()
{
}

// FUNCTION: ISLAND2 0x0040db10
void cUnk40dae0::FUN_0040db10(int a, char** b, char* c)
{
	int i;

	unk0x14 = (struct sUnk0040ca40*) realloc(unk0x14, (a + unk0x10) * sizeof(struct sUnk0040ca40));
	for (i = 0; i < a; i++) {
		memset(&unk0x14[i + unk0x10], 0, sizeof(struct sUnk0040ca40));
		FUN_0040ca40(b[i], &unk0x14[i + unk0x10], c[i]);
	}
	unk0x10 += a;
}

// FUNCTION: ISLAND2 0x0040dbb0
int cUnk40dae0::FUN_0040dbb0(int a)
{
	int first = unk0x10;

	unk0x14 = (struct sUnk0040ca40*) realloc(unk0x14, (a + unk0x10) * sizeof(struct sUnk0040ca40));
	memset(&unk0x14[unk0x10], 0, a * sizeof(struct sUnk0040ca40));
	unk0x10 += a;
	return first;
}

// FUNCTION: ISLAND2 0x0040dc20
void cUnk40dae0::FUN_0040dc20(FILE* a, int b)
{
}

// FUNCTION: ISLAND2 0x0040dc30
int cUnk40dae0::FUN_0040dc30(int a, int* b)
{
	if (!a)
		return NOT_SET;
	unk0x1c = (class cUnk411390**) realloc(unk0x1c, (unk0x18 + 1) * sizeof(class cUnk411390*));
	unk0x1c[unk0x18] = new (FILE_NAME, 1453) cUnk411390(unk0x10, a, b);
	return unk0x18++;
}

// FUNCTION: ISLAND2 0x0040dce0
int cUnk40dae0::FUN_0040dce0(int a, struct sUnk00411420* b)
{
	unk0x0c = (class cUnk411420**) realloc(unk0x0c, (unk0x08 + 1) * sizeof(class cUnk411420*));
	unk0x0c[unk0x08] = new (FILE_NAME, 1459) cUnk411420(a, b);
	return unk0x08++;
}

// FUNCTION: ISLAND2 0x0040dd70
void cUnk40dae0::FUN_0040dd70(int a)
{
	unk0x00 = a;
}

// FUNCTION: ISLAND2 0x0040dd80
void cUnk40dae0::FUN_0040dd80(int a, int b, int c)
{
	unk0x1c[a]->FUN_00411400(b, c);
}

// FUNCTION: ISLAND2 0x0040dda0
void FUN_0040dda0(int a)
{
	g_unk0x0097a0f8.FUN_0040ddb0(a);
}

// FUNCTION: ISLAND2 0x0040ddb0
void cUnk40dae0::FUN_0040ddb0(int a)
{
	FUN_0040a8f0(g_unk0x00976078->SetTexture(a, NULL));
	g_unk0x0089528c = -1;
}

// FUNCTION: ISLAND2 0x0040dde0
void cUnk40dae0::FUN_0040dde0(int a)
{
	int texture;

	if (a < unk0x1c[unk0x00]->unk0x04 && a >= 0)
		texture = unk0x1c[unk0x00]->unk0x08[a];
	else
		texture = 0;
	if (texture == g_unk0x0089528c)
		return;
	if (g_unk0x008929b8 && g_unk0x0097a244 > 1 && a != *(int*) g_unk0x0097a248[1])
		texture = 0;
	if (texture < 0 || texture > unk0x10) {
		FUN_00407ba0(14);
		texture = 0;
	}
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_ADDRESSU, unk0x14[texture].unk0x88));
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_ADDRESSV, unk0x14[texture].unk0x8c));
	if (unk0x14[texture].unk0xb8->IsLost())
		unk0x14[texture].unk0xb8->Restore();
	g_unk0x0089528c = texture;
	FUN_0040a8f0(g_unk0x00976078->SetTexture(0, unk0x14[texture].unk0xb8));
}

// FUNCTION: ISLAND2 0x0040def0
void cUnk40dae0::FUN_0040def0(int a, int b)
{
	int texture = unk0x1c[unk0x00]->unk0x08[b];

	if (texture == g_unk0x0089528c && a == g_unk0x00895290)
		return;
	if (texture < 0)
		texture = 0;
	g_unk0x00895290 = a;
	if (texture < 0) {
		FUN_00407ba0(14);
		texture = 0;
	}
	if (texture >= unk0x10)
		texture = unk0x10 - 1;
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_ADDRESSU, unk0x14[texture].unk0x88));
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_ADDRESSV, unk0x14[texture].unk0x8c));
	if (unk0x14[texture].unk0xb8->IsLost())
		unk0x14[texture].unk0xb8->Restore();
	g_unk0x0089528c = texture;
	FUN_0040a8f0(g_unk0x00976078->SetTexture(a, unk0x14[texture].unk0xb8));
}

// FUNCTION: ISLAND2 0x0040dff0
void cUnk40dae0::FUN_0040dff0()
{
	int i;
	int j;

	for (i = 0; i < unk0x10; i++) {
		if (unk0x14[i].unk0xb8) {
			unk0x14[i].unk0xb8->Release();
			unk0x14[i].unk0xb8 = NULL;
			if (unk0x14[i].unk0xd4) {
				for (j = 0; j < unk0x14[i].unk0xd4->unk0x0c; j++)
					FUN_0041c050(unk0x14[i].unk0xd4->unk0x14[j]);
				FUN_0041c050(unk0x14[i].unk0xd4->unk0x14);
				FUN_0041c050(unk0x14[i].unk0xd4->unk0x1c);
				FUN_0041c050(unk0x14[i].unk0xd4);
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0040e0b0
void cUnk40dae0::FUN_0040e0b0()
{
	int i;

	for (i = 0; i < unk0x10; i++) {
		strcpy(unk0x14[i].unk0x04 + strlen(unk0x14[i].unk0x04) - 3, "tga");
		FUN_0040ca40(unk0x14[i].unk0x04, &unk0x14[i], unk0x14[i].unk0x84);
	}
	FUN_004262d0();
}

// FUNCTION: ISLAND2 0x0040e140
void FUN_0040e140(char* a)
{
	char line[16];
	FILE* fp;

	fp = FUN_0041db33(a, "rt", FILE_NAME, 1579);
	if (!fp) {
		MessageBox(NULL, a, "File does not exist!", MB_OK);
		exit(0);
	}
	fgets(line, sizeof(line), FUN_0041d5bd(fp));
	g_unk0x0097a0f8.FUN_0040dc20(fp, atoi(line));
	FUN_0041dbd9(fp, FILE_NAME, 1587);
}
