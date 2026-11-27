#include <iriberri.h>

IriResult IriImage_Create(IriImage* p_image, u16 width, u16 height)
{
    IriResult res = IRI_RESULT_OK;

    IRI_ASSERT(p_image != NULL);
    
    if (width == 0 || height == 0)
    {
        return IRI_RESULT_BADARGS;
    }

    if (p_image->pPixelsBuf != NULL)
    {
        res = IriImage_Destroy(p_image);
        if (IRI_RESULT_FAILED(res))
        {
            return res;
        }
    }
    IRI_ASSERT(p_image->pPixelsBuf == NULL);

    p_image->Width = width;
    p_image->Height = height;
    p_image->PixelsBufSize = sizeof(IriColor) * p_image->Width * p_image->Height;
    p_image->pPixelsBuf = IRI_ALLOCATE(p_image->PixelsBufSize);
    if (p_image->pPixelsBuf == NULL)
    {
        IRI_ERR("Failed to allocate Image %u x %u -> %u!", p_image->Width, p_image->Height, p_image->PixelsBufSize);
        return IRI_RESULT_NOMEM;
    }
    return IRI_RESULT_OK;
}

IriResult IriImage_Destroy(IriImage* p_image)
{
    IRI_ASSERT(p_image != NULL);

    if (p_image->Width == 0 || p_image->Height == 0)
    {
        IRI_ASSERT(p_image->pPixelsBuf != NULL);
    }
    if (p_image->pPixelsBuf != NULL)
    {
        IRI_ASSERT(p_image->Width != 0 && p_image->Height != 0);
    }
    if (p_image->pPixelsBuf)
    {
        IRI_FREE(p_image->pPixelsBuf);
        p_image->pPixelsBuf = NULL;
    }
    p_image->Width = p_image->Height = 0;
    return IRI_RESULT_OK;
}

IriResult IriImage_Clear(IriImage* p_image)
{
    IRI_ASSERT(p_image != NULL);

    if (p_image->Width == 0 || p_image->Height == 0 || p_image->pPixelsBuf == NULL)
    {
        return IRI_RESULT_NOWORK;
    }

    memset(p_image->pPixelsBuf, 0, p_image->PixelsBufSize);

    return IRI_RESULT_OK;
}