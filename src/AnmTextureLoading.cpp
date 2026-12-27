#include "AnmResource.hpp"
#include "AnmD3DX.hpp"
#include "Supervisor.hpp"
#include "Chain.hpp"
#include "FileSystem.hpp"

#include <stdio.h>
#include <stdlib.h>

// Shared format indices used by archive entries and embedded texture headers.
extern const D3DFORMAT g_AnmTextureFormats[9] = {
    D3DFMT_UNKNOWN, D3DFMT_A8R8G8B8, D3DFMT_A1R5G5B5,
    D3DFMT_R5G6B5, D3DFMT_R8G8B8, D3DFMT_A4R4G4B4,
    D3DFMT_A8R3G3B2, D3DFMT_A8, D3DFMT_R3G3B2
};

extern const int g_AnmTextureBytesPerPixel[9] = { 4, 4, 2, 2, 3, 2, 2, 1, 1 };

namespace AnmHelpers
{
    void __stdcall FillTransparentTextureColors(AnmTextureEntry *entry);
}

namespace
{
    template <typename T>
    inline void ReleaseTextureObject(T *&object)
    {
        if (object != 0)
        {
            object->Release();
            object = 0;
        }
    }
}

namespace AnmHelpers
{
    struct TextureColor8888
    {
        unsigned char blue, green, red, alpha;
    };

    struct TextureColor1555
    {
        unsigned short blue : 5;
        unsigned short green : 5;
        unsigned short red : 5;
        unsigned short alpha : 1;
    };

    struct TextureColor4444
    {
        unsigned short blue : 4;
        unsigned short green : 4;
        unsigned short red : 4;
        unsigned short alpha : 4;
    };

    struct TextureColor8332
    {
        unsigned short blue : 2;
        unsigned short green : 3;
        unsigned short red : 3;
        unsigned short alpha : 8;
    };

inline int __stdcall NormalizeTextureFormat(int format)
{
    if ((g_Supervisor.textureFormatFlags & 1) != 0)
    {
        D3DFORMAT value = g_AnmTextureFormats[format];
        if (value == D3DFMT_A8R8G8B8 || value == D3DFMT_UNKNOWN)
            format = 5;
        else if (value == D3DFMT_R8G8B8)
            format = 3;
    }
    return format;
}

inline void __stdcall AccumulateTextureColor8888(
    unsigned int *sums, const TextureColor8888 *pixel, unsigned int *count)
{
    if (pixel->alpha != 0)
    {
        sums[0] += pixel->red;
        sums[1] += pixel->green;
        sums[2] += pixel->blue;
        ++*count;
    }
}

inline void __stdcall AccumulateTextureColor1555(
    unsigned int *sums, const unsigned short *pixel, unsigned int *count)
{
    const TextureColor1555 &color = *reinterpret_cast<const TextureColor1555 *>(pixel);
    if (color.alpha != 0)
    {
        sums[0] += color.red;
        sums[1] += color.green;
        sums[2] += color.blue;
        ++*count;
    }
}

inline void __stdcall AccumulateTextureColor4444(
    unsigned int *sums, const unsigned short *pixel, unsigned int *count)
{
    const TextureColor4444 &color = *reinterpret_cast<const TextureColor4444 *>(pixel);
    if (color.alpha != 0)
    {
        sums[0] += color.red;
        sums[1] += color.green;
        sums[2] += color.blue;
        ++*count;
    }
}

inline void __stdcall AccumulateTextureColor8332(
    unsigned int *sums, const TextureColor8332 *pixel, unsigned int *count)
{
    if (pixel->alpha != 0)
    {
        sums[0] += pixel->red;
        sums[1] += pixel->green;
        sums[2] += pixel->blue;
        ++*count;
    }
}
}

void __stdcall AnmHelpers::FillTransparentTextureColors(AnmTextureEntry *entry)
{
    IDirect3DSurface9 *surface = 0;
    reinterpret_cast<IDirect3DTexture9 *>(entry->texture)->GetSurfaceLevel(0, &surface);
    D3DSURFACE_DESC desc;
    surface->GetDesc(&desc);
    D3DLOCKED_RECT locked;
    surface->LockRect(&locked, 0, 0);
    switch (desc.Format)
    {
    case D3DFMT_UNKNOWN:
    case D3DFMT_A8R8G8B8:
    {
        for (unsigned int y = 0; y < desc.Height; ++y)
        {
            TextureColor8888 *pixel = reinterpret_cast<TextureColor8888 *>(
                static_cast<unsigned char *>(locked.pBits) + y * locked.Pitch);
            for (unsigned int x = 0; x < desc.Width; ++pixel, ++x)
            {
                if (pixel->alpha == 0)
                {
                    unsigned int sums[3];
                    sums[0] = sums[1] = sums[2] = 0;
                    unsigned int count = 0;
                    if (x > 0)
                        AnmHelpers::AccumulateTextureColor8888(sums, pixel - 1, &count);
                    if (x < desc.Width - 1)
                        AnmHelpers::AccumulateTextureColor8888(sums, pixel + 1, &count);
                    if (y > 0)
                        AnmHelpers::AccumulateTextureColor8888(sums,
                            pixel - locked.Pitch / 4, &count);
                    if (y < desc.Height - 1)
                        AnmHelpers::AccumulateTextureColor8888(sums,
                            pixel + locked.Pitch / 4, &count);
                    if (count > 1)
                    {
                        sums[0] /= count;
                        sums[1] /= count;
                        sums[2] /= count;
                    }
                    pixel->red = static_cast<unsigned char>(sums[0]);
                    pixel->green = static_cast<unsigned char>(sums[1]);
                    pixel->blue = static_cast<unsigned char>(sums[2]);
                }
            }
        }
        break;
    }
    case D3DFMT_A1R5G5B5:
    {
        for (unsigned int y = 0; y < desc.Height; ++y)
        {
            TextureColor1555 *pixel = reinterpret_cast<TextureColor1555 *>(
                static_cast<unsigned char *>(locked.pBits) + y * locked.Pitch);
            for (unsigned int x = 0; x < desc.Width; ++pixel, ++x)
            {
                if (pixel->alpha == 0)
                {
                    unsigned int sums[3];
                    sums[0] = sums[1] = sums[2] = 0;
                    unsigned int count = 0;
                    if (x > 0)
                        AnmHelpers::AccumulateTextureColor1555(sums,
                            reinterpret_cast<const unsigned short *>(pixel - 1), &count);
                    if (x < desc.Width - 1)
                        AnmHelpers::AccumulateTextureColor1555(sums,
                            reinterpret_cast<const unsigned short *>(pixel + 1), &count);
                    if (y > 0)
                        AnmHelpers::AccumulateTextureColor1555(sums,
                            reinterpret_cast<const unsigned short *>(pixel - locked.Pitch / 2), &count);
                    if (y < desc.Height - 1)
                        AnmHelpers::AccumulateTextureColor1555(sums,
                            reinterpret_cast<const unsigned short *>(pixel + locked.Pitch / 2), &count);
                    if (count > 1)
                    {
                        sums[0] /= count;
                        sums[1] /= count;
                        sums[2] /= count;
                    }
                    pixel->red = static_cast<unsigned char>(sums[0]);
                    pixel->green = static_cast<unsigned char>(sums[1]);
                    pixel->blue = static_cast<unsigned char>(sums[2]);
                }
            }
        }
        break;
    }
    case D3DFMT_A4R4G4B4:
    {
        for (unsigned int y = 0; y < desc.Height; ++y)
        {
            TextureColor4444 *pixel = reinterpret_cast<TextureColor4444 *>(
                static_cast<unsigned char *>(locked.pBits) + y * locked.Pitch);
            for (unsigned int x = 0; x < desc.Width; ++pixel, ++x)
            {
                if (pixel->alpha == 0)
                {
                    unsigned int sums[3];
                    sums[0] = sums[1] = sums[2] = 0;
                    unsigned int count = 0;
                    if (x > 0)
                        AnmHelpers::AccumulateTextureColor4444(sums,
                            reinterpret_cast<const unsigned short *>(pixel - 1), &count);
                    if (x < desc.Width - 1)
                        AnmHelpers::AccumulateTextureColor4444(sums,
                            reinterpret_cast<const unsigned short *>(pixel + 1), &count);
                    if (y > 0)
                        AnmHelpers::AccumulateTextureColor4444(sums,
                            reinterpret_cast<const unsigned short *>(pixel - locked.Pitch / 2), &count);
                    if (y < desc.Height - 1)
                        AnmHelpers::AccumulateTextureColor4444(sums,
                            reinterpret_cast<const unsigned short *>(pixel + locked.Pitch / 2), &count);
                    if (count > 1)
                    {
                        sums[0] /= count;
                        sums[1] /= count;
                        sums[2] /= count;
                    }
                    pixel->red = static_cast<unsigned char>(sums[0]);
                    pixel->green = static_cast<unsigned char>(sums[1]);
                    pixel->blue = static_cast<unsigned char>(sums[2]);
                }
            }
        }
        break;
    }
    case D3DFMT_A8R3G3B2:
    {
        for (unsigned int y = 0; y < desc.Height; ++y)
        {
            TextureColor8332 *pixel = reinterpret_cast<TextureColor8332 *>(
                static_cast<unsigned char *>(locked.pBits) + y * locked.Pitch);
            for (unsigned int x = 0; x < desc.Width; ++pixel, ++x)
            {
                if (pixel->alpha == 0)
                {
                    unsigned int sums[3];
                    sums[0] = sums[1] = sums[2] = 0;
                    unsigned int count = 0;
                    if (x > 0)
                        AnmHelpers::AccumulateTextureColor8332(sums, pixel - 1, &count);
                    if (x < desc.Width - 1)
                        AnmHelpers::AccumulateTextureColor8332(sums, pixel + 1, &count);
                    if (y > 0)
                        AnmHelpers::AccumulateTextureColor8332(sums,
                            pixel - locked.Pitch / 2, &count);
                    if (y < desc.Height - 1)
                        AnmHelpers::AccumulateTextureColor8332(sums,
                            pixel + locked.Pitch / 2, &count);
                    if (count > 1)
                    {
                        sums[0] /= count;
                        sums[1] /= count;
                        sums[2] /= count;
                    }
                    pixel->red = static_cast<unsigned char>(sums[0]);
                    pixel->green = static_cast<unsigned char>(sums[1]);
                    pixel->blue = static_cast<unsigned char>(sums[2]);
                }
            }
        }
        break;
    }
    }
    surface->UnlockRect();
    surface->Release();
}

int AnmTextureEntry::LoadTextureFile(int format, const char *filename, unsigned int colorKey)
{
    format = AnmHelpers::NormalizeTextureFormat(format);
    char path[260];
    sprintf(path, "%s", filename);
    int size;
    unsigned char *data = FileSystem::OpenPath(path, &size, 1);
    if (data == 0)
        return -1;

    rawDataSize = size;
    if (D3DXCreateTextureFromFileInMemoryEx(g_Supervisor.d3dDevice,
        data, size, 0, 0, 0, 0, g_AnmTextureFormats[format],
        D3DPOOL_MANAGED, 1, 0xFFFFFFFFU, colorKey, 0, 0,
        reinterpret_cast<IDirect3DTexture9 **>(&texture)) != D3D_OK)
    {
        free(data);
        return -1;
    }

    flags &= ~1U;
    AnmHelpers::FillTransparentTextureColors(this);
    bytesPerPixel = g_AnmTextureBytesPerPixel[format];
    rawData = data;
    return 0;
}

int AnmTextureEntry::UploadTextureImage(
    const void *data, unsigned int size, int format, int isEmbedded)
{
    int actualFormat = AnmHelpers::NormalizeTextureFormat(format);
    flags &= ~1U;
    rawDataSize = size;
    IDirect3DSurface9 *surface = 0;
    reinterpret_cast<IDirect3DTexture9 *>(texture)->GetSurfaceLevel(0, &surface);
    RECT sourceRect;
    RECT destinationRect;
    if (isEmbedded == 0)
    {
        D3DXLoadSurfaceFromFileInMemory(surface, 0, 0, data, size, 0, 1, 0, 0);
    }
    else
    {
        const AnmArchiveEntry *entry = static_cast<const AnmArchiveEntry *>(data);
        const AnmEmbeddedTexture *pixels = reinterpret_cast<const AnmEmbeddedTexture *>(
            static_cast<const unsigned char *>(data) + entry->textureOffset);
        sourceRect.left = 0;
        sourceRect.top = 0;
        sourceRect.right = pixels->width;
        sourceRect.bottom = pixels->height;
        destinationRect.left = 0;
        destinationRect.top = 0;
        destinationRect.right = pixels->width;
        destinationRect.bottom = pixels->height;
        D3DXLoadSurfaceFromMemory(surface, 0, &destinationRect, pixels + 1,
            g_AnmTextureFormats[pixels->format], pixels->width * g_AnmTextureBytesPerPixel[pixels->format],
            0, &sourceRect, 1, 0);
    }
    surface->Release();
    AnmHelpers::FillTransparentTextureColors(this);
    bytesPerPixel = g_AnmTextureBytesPerPixel[actualFormat];
    return 0;
}

int AnmTextureEntry::UploadTextureRegion(
    const void *data, unsigned int size, int format, int destinationY, int isEmbedded)
{
    int actualFormat = AnmHelpers::NormalizeTextureFormat(format);
    flags &= ~1U;
    rawDataSize = size;
    IDirect3DSurface9 *surface = 0;
    reinterpret_cast<IDirect3DTexture9 *>(texture)->GetSurfaceLevel(0, &surface);
    if (isEmbedded == 0)
    {
        D3DSURFACE_DESC desc;
        RECT destinationRect;
        surface->GetDesc(&desc);
        destinationRect.left = 0;
        destinationRect.top = destinationY;
        destinationRect.right = desc.Width;
        destinationRect.bottom = desc.Height;
        D3DXLoadSurfaceFromFileInMemory(surface, 0, &destinationRect,
            data, size, 0, 1, 0, 0);
    }
    else
    {
        RECT sourceRect;
        RECT destinationRect;
        const AnmArchiveEntry *entry = static_cast<const AnmArchiveEntry *>(data);
        const AnmEmbeddedTexture *pixels = reinterpret_cast<const AnmEmbeddedTexture *>(
            static_cast<const unsigned char *>(data) + entry->textureOffset);
        sourceRect.left = 0;
        sourceRect.top = 0;
        sourceRect.right = pixels->width;
        sourceRect.bottom = pixels->height;
        destinationRect.left = 0;
        destinationRect.top = destinationY;
        destinationRect.right = pixels->width;
        destinationRect.bottom = pixels->height + destinationY;
        D3DXLoadSurfaceFromMemory(surface, 0, &destinationRect, pixels + 1,
            g_AnmTextureFormats[pixels->format], pixels->width * g_AnmTextureBytesPerPixel[pixels->format],
            0, &sourceRect, 1, 0);
    }
    surface->Release();
    AnmHelpers::FillTransparentTextureColors(this);
    bytesPerPixel = g_AnmTextureBytesPerPixel[actualFormat];
    return 0;
}

int AnmTextureEntry::CreateEmptyTexture(unsigned int width, unsigned int height, int format)
{
    flags &= ~1U;
    D3DXCreateTexture(g_Supervisor.d3dDevice, width, height, 1, 0,
        g_AnmTextureFormats[format], D3DPOOL_MANAGED,
        reinterpret_cast<IDirect3DTexture9 **>(&texture));
    bytesPerPixel = g_AnmTextureBytesPerPixel[format];
    return width * height * g_AnmTextureBytesPerPixel[format];
}

int AnmTextureEntry::CreateRenderTarget()
{
    flags |= 1U;
    g_Supervisor.d3dDevice->CreateTexture(
        g_Supervisor.backBufferWidth, g_Supervisor.backBufferHeight,
        1, D3DUSAGE_RENDERTARGET,
        static_cast<D3DFORMAT>(g_Supervisor.backBufferFormat),
        D3DPOOL_DEFAULT, reinterpret_cast<IDirect3DTexture9 **>(&texture), 0);
    bytesPerPixel = g_Supervisor.backBufferFormat == D3DFMT_X8R8G8B8 ? 4 : 2;
    return 0;
}

int AnmTextureEntry::LoadExternalTexture(int format, unsigned int width, unsigned int height, int offsetX, int offsetY)
{
    format = AnmHelpers::NormalizeTextureFormat(format);

    flags &= ~1U;
    IDirect3DTexture9 *sourceTexture;
    if (D3DXCreateTextureFromFileInMemoryEx(g_Supervisor.d3dDevice,
        rawData, rawDataSize, 0, 0, 0, 0, g_AnmTextureFormats[format],
        D3DPOOL_MANAGED, 1, 0xFFFFFFFFU, 0, 0, 0, &sourceTexture) != D3D_OK)
    {
        return -1;
    }

    IDirect3DSurface9 *sourceSurface;
    sourceTexture->GetSurfaceLevel(0, &sourceSurface);
    D3DSURFACE_DESC desc;
    sourceSurface->GetDesc(&desc);
    if (desc.Width == static_cast<UINT>(width) && desc.Height == static_cast<UINT>(height))
    {
        texture = sourceTexture;
        ReleaseTextureObject(sourceSurface);
    }
    else
    {
        D3DXCreateTexture(g_Supervisor.d3dDevice, width, height, 0, 0,
            g_AnmTextureFormats[format], D3DPOOL_MANAGED,
            reinterpret_cast<IDirect3DTexture9 **>(&texture));
        IDirect3DSurface9 *destinationSurface;
        reinterpret_cast<IDirect3DTexture9 *>(texture)->GetSurfaceLevel(0, &destinationSurface);

        int copyWidth = width;
        int copyHeight = height;
        if (static_cast<int>(width) + offsetX > static_cast<int>(desc.Width))
            copyWidth = desc.Width - offsetX;
        if (static_cast<int>(height) + offsetY > static_cast<int>(desc.Height))
            copyHeight = desc.Height - offsetY;
        RECT sourceRect;
        sourceRect.left = offsetX;
        sourceRect.top = offsetY;
        sourceRect.right = copyWidth + offsetX;
        sourceRect.bottom = copyHeight + offsetY;
        if (D3DXLoadSurfaceFromSurface(destinationSurface, 0, 0,
            sourceSurface, 0, &sourceRect, 1, 0) != D3D_OK)
        {
            ChainDebugLog("D3DXLoadSurfaceFromSurface error\n", g_AnmTextureFormats[format]);
        }
        ReleaseTextureObject(sourceSurface);
        ReleaseTextureObject(destinationSurface);
        ReleaseTextureObject(sourceTexture);
    }

    AnmHelpers::FillTransparentTextureColors(this);
    bytesPerPixel = g_AnmTextureBytesPerPixel[format];
    return g_AnmTextureBytesPerPixel[format] * width * height;
}

int AnmTextureEntry::LoadEmbeddedTexture(const AnmEmbeddedTexture *data, int format, unsigned int width, unsigned int height)
{
    IDirect3DSurface9 *surface = 0;
    format = AnmHelpers::NormalizeTextureFormat(format);

    flags &= ~1U;
    RECT rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = data->width;
    rect.bottom = data->height;
    if (D3DXCreateTexture(g_Supervisor.d3dDevice, width, height, 1, 0,
        g_AnmTextureFormats[format], D3DPOOL_MANAGED,
        reinterpret_cast<IDirect3DTexture9 **>(&texture)) != D3D_OK)
    {
        ReleaseTextureObject(surface);
        return -1;
    }

    reinterpret_cast<IDirect3DTexture9 *>(texture)->GetSurfaceLevel(0, &surface);
    D3DXLoadSurfaceFromMemory(surface, 0, &rect, data + 1,
        g_AnmTextureFormats[data->format], data->width * g_AnmTextureBytesPerPixel[data->format],
        0, &rect, 1, 0);
    bytesPerPixel = g_AnmTextureBytesPerPixel[format];
    ReleaseTextureObject(surface);
    return g_AnmTextureBytesPerPixel[format] * width * height;
}
