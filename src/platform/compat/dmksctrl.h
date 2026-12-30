// The properties of the synthesizer of DirectMusic, for its reverberation. The one here has none, so nothing gives such an object.
#ifndef COMPAT_DMKSCTRL_H
#define COMPAT_DMKSCTRL_H

#include <ddraw.h>

#define KSPROPERTY_TYPE_GET 1
#define KSPROPERTY_TYPE_SET 2

typedef struct {
	GUID Set;
	ULONG Id;
	ULONG Flags;
} KSPROPERTY;

struct IKsControl : IUnknown {
	virtual HRESULT KsProperty(KSPROPERTY* property, ULONG size, void* data, ULONG dataSize, ULONG* returned) = 0;
};

extern const GUID IID_IKsControl;
extern const GUID GUID_DMUS_PROP_Effects;

#endif
