#include "ImageLoader.h"
#define STBI_ONLY_BMP
#define STBI_ONLY_PNG
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "herrors.h"
/*
 * Set the pixel at (x, y) to the given value
 * NOTE: The surface must be locked before calling this!
 */
Uint8* getpixelp(SDL_Surface* surface, int x, int y)
{
	int bpp = surface->format->BytesPerPixel;
	/* Here p is the address to the pixel we want to set */
	Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;

	return p;
}
void putpixel(SDL_Surface* surface, int x, int y, Uint32 pixel)
{
	int bpp = surface->format->BytesPerPixel;
	/* Here p is the address to the pixel we want to set */
	Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;

	switch (bpp) {
	case 1:
		*p = pixel;
		break;

	case 2:
		*(Uint16*)p = pixel;
		break;

	case 3:
		if (SDL_BYTEORDER == SDL_BIG_ENDIAN) {
			p[0] = (pixel >> 16) & 0xff;
			p[1] = (pixel >> 8) & 0xff;
			p[2] = pixel & 0xff;
		}
		else {
			p[0] = pixel & 0xff;
			p[1] = (pixel >> 8) & 0xff;
			p[2] = (pixel >> 16) & 0xff;
		}
		break;

	case 4:
		*(Uint32*)p = pixel;
		break;
	}
}

Uint8* getpixel_stb(unsigned char* image_data, int x, int y, int width, int height, int numchannels)
{
	int bpp = numchannels;
	int pitch = width * bpp;
	/* Here p is the address to the pixel we want to set */
	Uint8* p = (Uint8*)image_data + y * pitch + x * bpp;

	return p;
}

SDL_Surface* STB_IMAGE_2_SDL(unsigned char* image_data, int width, int height, int numchannels)
{
	if (numchannels != 4) return NULL;

	SDL_Surface* surf = SDL_CreateRGBSurface(SDL_SWSURFACE | SDL_SRCALPHA | SDL_SRCCOLORKEY, width, height, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	if (NULL == surf)return NULL;


	for (int y = 0; y < height; y++)
		for (int x = 0; x < width; x++)
		{

			Uint8* col = getpixel_stb(image_data, x, y, width, height, numchannels);
			//putpixel(surf,x,y, Uint32 pixel)
			Uint8* pix = getpixelp(surf, x, y);
#if 1
			//BGRA FORMAT FOR WINDOWS
			pix[0] = col[2];
			pix[1] = col[1];
			pix[2] = col[0];
			pix[3] = col[3];
#else
			pix[3] = color.rgbRed;
			pix[2] = color.rgbGreen;
			pix[1] = color.rgbBlue;
			pix[0] = color.rgbReserved;
#endif
		}

	return surf;
}

/** Generic image loader
	@param lpszPathName Pointer to the full file name
	@param flag Optional load flag constant
	@return Returns the loaded dib if successful, returns NULL otherwise
	todo fix summary
*/
unsigned char* GenericLoader(const char* lpszPathName, int* pWidth, int* pHeight, int* pChannels, int desiredChannels = 4)
{
	TRACE("Generic Loader trying to load:%s", lpszPathName);
	unsigned char* data = stbi_load(lpszPathName, pWidth, pHeight, pChannels, desiredChannels);
	if (data == NULL)
	{
		TRACE("Generic Loader failed trying to load:%s", lpszPathName);
		return NULL;
	}

	TRACE("Loaded :%s OK w:%i h:%i c:%i desired:%i", lpszPathName, (pWidth != NULL) ? (*pWidth) : 0, (pHeight != NULL) ? (*pHeight) : 0, (pChannels != NULL) ? (*pChannels) : 0, desiredChannels);
	return data;
}

SDL_Surface* LoadImageFile(const char* filename, int* out_w, int* out_h, int* out_c)
{
	//FIBITMAP* fib = GenericLoader(filename, 0);
	int w, h, c;
	// stbi_load always returns 'desired' channels per pixel; 'c' is only the file's original channel count
	const int desired = 4;
	unsigned char* data = GenericLoader(filename, &w, &h, &c, desired);
	if (data == NULL)
	{
		TRACE("LoadIMageFile(%s) - Unable to load");
		return NULL;
	}
	//if (NULL == fib)return NULL;

	SDL_Surface* surf = STB_IMAGE_2_SDL(data, w, h, desired);
	//FreeImage_Unload(fib);
	if (NULL == surf)
	{
		stbi_image_free(data);
		data = NULL;

		TRACE("LoadImageFile(%s) - unable to get SDL Surface", filename);
		return NULL;
	}

	stbi_image_free(data);
	data = NULL;

	if (out_w != NULL) *out_w = w;
	if (out_h != NULL) *out_h = h;
	if (out_c != NULL) *out_c = c;

	TRACE("LoadImageFile(%s, width:%i height:%i channels:%i", filename, (out_w != NULL) ? *out_w : 0, (out_h != NULL) ? *out_h : 0, (out_c != NULL) ? *out_c : 0);
	return surf;
}