#include "SDL_Defs.h"
#include <stdlib.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "herrors.h"
#include "SDL_Blitter.h"
#include <stdarg.h>
#include <string.h>
#include "SDL_gfxBlitFunc.h"
//Color routines below are part of the Allegro game programming library
//Author:By Shawn Hargreaves
//Allegro homepage, http://www.talula.demon.co.uk/allegro/.
//Conversion functions from allegro.h/graphics.c/color.c
//Slight Modifications by Sulaiman Abdul-Khabir
//NOTE: 8-bit .bmps may not work on release

int _rgb_r_shift_15 = 10;              /* truecolor pixel format */
int _rgb_g_shift_15 = 5;
int _rgb_b_shift_15 = 0;
int _rgb_r_shift_16 = 11;
int _rgb_g_shift_16 = 5;
int _rgb_b_shift_16 = 0;
int _rgb_r_shift_24 = 16;
int _rgb_g_shift_24 = 8;
int _rgb_b_shift_24 = 0;
int _rgb_r_shift_32 = 16;
int _rgb_g_shift_32 = 8;
int _rgb_b_shift_32 = 0;


/* lookup table for scaling 5 bit colors up to 8 bits */
int _rgb_scale_5[32] =
{
	0, 8, 16, 24, 32, 41, 49, 57,
	65, 74, 82, 90, 98, 106, 115, 123,
	131, 139, 148, 156, 164, 172, 180, 189,
	197, 205, 213, 222, 230, 238, 246, 255
};


/* lookup table for scaling 6 bit colors up to 8 bits */
int _rgb_scale_6[64] =
{
	0, 4, 8, 12, 16, 20, 24, 28,
	32, 36, 40, 44, 48, 52, 56, 60,
	64, 68, 72, 76, 80, 85, 89, 93,
	97, 101, 105, 109, 113, 117, 121, 125,
	129, 133, 137, 141, 145, 149, 153, 157,
	161, 165, 170, 174, 178, 182, 186, 190,
	194, 198, 202, 206, 210, 214, 218, 222,
	226, 230, 234, 238, 242, 246, 250, 255
};

#define __INLINE__ inline

static glRBGA* _current_pallete = NULL;

__INLINE__ int getr8(int c)
{
	return _rgb_scale_6[(int)_current_pallete[c].red];
}


__INLINE__ int getg8(int c)
{
	return _rgb_scale_6[(int)_current_pallete[c].green];
}


__INLINE__ int getb8(int c)
{
	return _rgb_scale_6[(int)_current_pallete[c].blue];
}


__INLINE__ int getr15(int c)
{
	return _rgb_scale_5[(c >> _rgb_r_shift_15) & 0x1F];
}


__INLINE__ int getg15(int c)
{
	return _rgb_scale_5[(c >> _rgb_g_shift_15) & 0x1F];
}


__INLINE__ int getb15(int c)
{
	return _rgb_scale_5[(c >> _rgb_b_shift_15) & 0x1F];
}


__INLINE__ int getr16(int c)
{
	return _rgb_scale_5[(c >> _rgb_r_shift_16) & 0x1F];
}


__INLINE__ int getg16(int c)
{
	return _rgb_scale_6[(c >> _rgb_g_shift_16) & 0x3F];
}


__INLINE__ int getb16(int c)
{
	return _rgb_scale_5[(c >> _rgb_b_shift_16) & 0x1F];
}


__INLINE__ int getr24(int c)
{
	return ((c >> _rgb_r_shift_24) & 0xFF);
}


__INLINE__ int getg24(int c)
{
	return ((c >> _rgb_g_shift_24) & 0xFF);
}


__INLINE__ int getb24(int c)
{
	return ((c >> _rgb_b_shift_24) & 0xFF);
}


__INLINE__ int getr32(int c)
{
	return ((c >> _rgb_r_shift_32) & 0xFF);
}


__INLINE__ int getg32(int c)
{
	return ((c >> _rgb_g_shift_32) & 0xFF);
}


__INLINE__ int getb32(int c)
{
	return ((c >> _rgb_b_shift_32) & 0xFF);
}
/* getr_depth:
 *  Extracts the red component (ranging 0-255) from a pixel in the format
 *  being used by the specified color depth.
 */
int getr_depth(int color_depth, int c)
{
	switch (color_depth) {

	case 8:
		return getr8(c);

	case 15:
		return getr15(c);

	case 16:
		return getr16(c);

	case 24:
		return getr24(c);

	case 32:
		return getr32(c);
	}

	return 0;
}



/* getg_depth:
 *  Extracts the green component (ranging 0-255) from a pixel in the format
 *  being used by the specified color depth.
 */
int getg_depth(int color_depth, int c)
{
	switch (color_depth) {

	case 8:
		return getg8(c);

	case 15:
		return getg15(c);

	case 16:
		return getg16(c);

	case 24:
		return getg24(c);

	case 32:
		return getg32(c);
	}

	return 0;
}



/* getb_depth:
 *  Extracts the blue component (ranging 0-255) from a pixel in the format
 *  being used by the specified color depth.
 */
int getb_depth(int color_depth, int c)
{
	switch (color_depth) {

	case 8:
		return getb8(c);

	case 15:
		return getb15(c);

	case 16:
		return getb16(c);

	case 24:
		return getb24(c);

	case 32:
		return getb32(c);
	}

	return 0;
}
//----------------------------------------------------------------------------//
//Function: VARIOUS CONVERSION FUNCTIONS
//
//Purpose:
//
//Notes:   NOT TESTED EXTENSIVELY
//
//----------------------------------------------------------------------------//
//If the source surface is already 32bits or an error occured, NULL is returned
//Its the responsibily of the caller to free the source surface
//TODO: Test these conversion functions CreateXBitSurface()
FR_Surface* Create32BitSurface(FR_Surface* src)
{
	FR_Surface* dest = NULL;
	Uint8* d_pix;
	Uint8* s_pix;

	if (src->BitsPerPixel == 32)return NULL;

	dest = CreateNewSurface(src->flags, src->w, src->h, 32);
	if (NULL == dest)return NULL;

	d_pix = (Uint8*)dest->pixels;
	s_pix = (Uint8*)src->pixels;

	if (8 == src->BitsPerPixel)_current_pallete = src->colors;

	int i, j;
	int red, green, blue;
	int p24;

	for (i = 0; i < dest->h; i++)
		for (j = 0; j < dest->w; j++)
		{
			switch (src->BitsPerPixel) {
			case 8:
				red = getr_depth(src->BitsPerPixel, *s_pix);
				green = getg_depth(src->BitsPerPixel, *s_pix);
				blue = getb_depth(src->BitsPerPixel, *s_pix);
				s_pix++;
				break;
			case 15:
				red = getr_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				green = getg_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				blue = getb_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				s_pix += 2;
				break;
			case 16:
				red = getr_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				green = getg_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				blue = getb_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				s_pix += 2;
				break;
			case 24:
				p24 = ((*(s_pix + 2)) << 2) | ((*(s_pix + 1)) << 1) | (*s_pix);
				red = getr_depth(src->BitsPerPixel, p24);
				green = getg_depth(src->BitsPerPixel, p24);
				blue = getb_depth(src->BitsPerPixel, p24);
				s_pix += 3;
				break;
			default:
				TRACE("ERROR IN CREATE32BITSURFACE");
				break;
			}//end switch
			*((Uint32*)d_pix) = (255) | (red << 2) | (green << 1) | (blue);//alpha = 255
			d_pix += 4;
		} //end for

	_current_pallete = NULL;

	return dest;
}
//
//
//
FR_Surface* Create24BitSurface(FR_Surface* src)
{
	FR_Surface* dest = NULL;
	Uint8* d_pix;
	Uint8* s_pix;

	if (src->BitsPerPixel == 24)return NULL;

	dest = CreateNewSurface(src->flags, src->w, src->h, 24);
	if (NULL == dest)return NULL;

	d_pix = (Uint8*)dest->pixels;
	s_pix = (Uint8*)src->pixels;

	if (8 == src->BitsPerPixel)_current_pallete = src->colors;

	int i, j;
	int red, green, blue;
	Uint32 p32;

	for (i = 0; i < dest->h; i++)
		for (j = 0; j < dest->w; j++)
		{
			switch (src->BitsPerPixel) {
			case 8:
				red = getr_depth(src->BitsPerPixel, *s_pix);
				green = getg_depth(src->BitsPerPixel, *s_pix);
				blue = getb_depth(src->BitsPerPixel, *s_pix);
				s_pix++;
				break;
			case 15:
				red = getr_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				green = getg_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				blue = getb_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				s_pix += 2;
				break;
			case 16:
				red = getr_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				green = getg_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				blue = getb_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				s_pix += 2;
				break;
			case 32:
				p32 = *((Uint32*)s_pix);
				red = getr_depth(src->BitsPerPixel, p32);
				green = getg_depth(src->BitsPerPixel, p32);
				blue = getb_depth(src->BitsPerPixel, p32);
				s_pix += 4;
				break;
			default:
				TRACE("ERROR IN CREATE24BITSURFACE");
				break;
			}//end switch
			//*((Uint32*)s_pix)=(red<<2)|(green<<1)|(blue);//alpha = 255
			*(d_pix + 0) = blue;
			*(d_pix + 1) = green;
			*(d_pix + 2) = red;
			d_pix += 3;
		} //end for

	_current_pallete = NULL;

	return dest;
}
//
//
//
FR_Surface* Create8BitSurface(FR_Surface* src)
{
	FR_Surface* dest = NULL;
	Uint8* d_pix;
	Uint8* s_pix;

	if (src->BitsPerPixel == 8)return NULL;

	dest = CreateNewSurface(src->flags, src->w, src->h, 8);
	if (NULL == dest)return NULL;

	d_pix = (Uint8*)dest->pixels;
	s_pix = (Uint8*)src->pixels;

	if (8 == src->BitsPerPixel)_current_pallete = src->colors;

	int i, j;
	int red, green, blue;
	Uint32 p32, p24;

	for (i = 0; i < dest->h; i++)
		for (j = 0; j < dest->w; j++)
		{
			switch (src->BitsPerPixel) {
			case 15:
				red = getr_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				green = getg_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				blue = getb_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				s_pix += 2;
				break;
			case 16:
				red = getr_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				green = getg_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				blue = getb_depth(src->BitsPerPixel, *((Uint16*)s_pix));
				s_pix += 2;
				break;
			case 24:
				p24 = ((*(s_pix + 2)) << 2) | ((*(s_pix + 1)) << 1) | (*s_pix);
				red = getr_depth(src->BitsPerPixel, p24);
				green = getg_depth(src->BitsPerPixel, p24);
				blue = getb_depth(src->BitsPerPixel, p24);
				s_pix += 3;
				break;
			case 32:
				p32 = *((Uint32*)s_pix);
				red = getr_depth(src->BitsPerPixel, p32);
				green = getg_depth(src->BitsPerPixel, p32);
				blue = getb_depth(src->BitsPerPixel, p32);
				s_pix += 4;
				break;
			default:
				TRACE("ERROR IN CREATE8BITSURFACE");
				break;
			}//end switch

			*d_pix = (red + green + blue) / 3;  //approx. luminance value    TODO: Clamp [0-255]
			d_pix += 1;
		} //end for

	_current_pallete = NULL;

	return dest;
}
//----------------------------------------------------------------------------//
//Function:   FreeFR_Surface(FR_Surface* surf)
//
//Purpose:    Releases surface memory and surface structure
//
//Notes:
//         Input should be a pointer returned by LoadBMP or LoadTGA
//----------------------------------------------------------------------------//
void FreeFR_Surface(FR_Surface* surf)
{
	if (surf->colors)
		delete[](glRBGA*)surf->colors;

	if (surf->pixels)
		delete[](char*)surf->pixels;

	delete surf;

	surf = NULL;
}
//----------------------------------------------------------------------------//
//Function:  CreateNewSurface(Uint32 flags,int I_Width,int I_Height,int I_BitsPerPixel)
//
//Purpose:   Allocates a new surface
//
//Notes:
//
//----------------------------------------------------------------------------//
FR_Surface* CreateNewSurface(Uint32 flags, int I_Width, int I_Height, int I_BitsPerPixel)
{
	FR_Surface* surf;
	int BytesPP = (I_BitsPerPixel + 7) / 8;

	surf = new FR_Surface;
	if (NULL == surf)return NULL;
	memset(surf, 0, sizeof(FR_Surface));

	if (I_BitsPerPixel <= 8)
	{
		surf->colors = new glRBGA[256];
		if (NULL == surf->colors)
		{
			delete surf;
			return NULL;
		}
	}
	surf->flags = flags;
	surf->BitsPerPixel = I_BitsPerPixel;
	surf->BytesPerPixel = BytesPP;
	surf->w = I_Width;
	surf->h = I_Height;
	surf->pitch = surf->w * surf->BytesPerPixel;
	surf->pixels = (void*)new char[surf->pitch * surf->h];
	if (NULL == surf->pixels) {
		delete surf;
		return NULL;
	}
	return surf;
}
#if 0
//
//VARIOUS HELPER FUNCTIONS
//
long IO_FileSize(FR_RWops* in)
{
	long IO_CUR, IO_FS;
	//retrieve size of our data set
	IO_CUR = FR_RWtell(in);
	FR_RWseek(in, 0, SEEK_END);
	IO_FS = FR_RWtell(in) - IO_CUR;
	FR_RWseek(in, IO_CUR, SEEK_SET);

	return IO_FS;
}

unsigned short IO_ReadWORD(FR_RWops* in)
{
	long var;

	FR_RWread(in, &var, 2, 1);

	return (unsigned short)var;
}

unsigned long IO_ReadDWORD(FR_RWops* in)
{
	long var;

	FR_RWread(in, &var, 4, 1);

	return (unsigned long)var;
}

unsigned char IO_ReadBYTE(FR_RWops* in)
{
	long var;

	FR_RWread(in, &var, 1, 1);

	return (unsigned char)var;
}
//interesting effects (assumes 555)
short Reverse15_16(int i)
{
	int b = i & 0x001F;
	int g = (i >> 5) & 0x001f;
	int r = (i >> 10) & 0x001f;

	return ((b << 10) | (g << 5) | r);
}
//----------------------------------------------------------------------------//
//Function:   LoadTGA(FR_RWops* in)
//
//Purpose:    Imports a targa(.tga) file
//
//Notes:
//
//----------------------------------------------------------------------------//
FR_Surface* LoadTGA(FR_RWops* in)
{
	char B, M;
	long I_Width, I_Height;
	short I_BitsPerPixel;
	long compress_type;
	long image_offset;
	FR_Surface* image;
	bool bPal = false;
	int ID_len, image_type, image_disc;;


	ID_len = IO_ReadBYTE(in);//Length of image identification field (below)
	if (2 == IO_ReadBYTE(in)) bPal = true;
	if (bPal) {
		TRACE("Unable to handle paletted TARGA files");
		return NULL;
	}
	image_type = IO_ReadBYTE(in);
	if (image_type > 3)
	{
		TRACE("Unable to handle RLE coded images");
		return NULL;
	}
	IO_ReadWORD(in);//first color map entry
	IO_ReadWORD(in);//color map size
	IO_ReadBYTE(in);//color map entry size
	IO_ReadWORD(in);//X Left
	IO_ReadWORD(in);//Y Upper
	I_Width = IO_ReadWORD(in);
	I_Height = IO_ReadWORD(in);
	I_BitsPerPixel = IO_ReadBYTE(in);
	image_disc = IO_ReadBYTE(in);
	TRACE("W:%i H:%i BPP:%i T:%i D:%i", I_Width, I_Height, I_BitsPerPixel, image_type, image_disc);

	//creates special mask for 15/16 bit images if necessary (BPP =15/16)
	if (I_BitsPerPixel == 16)I_BitsPerPixel--; //To match TGA A555 to SDL (15bit)555(if necessary)
	image = CreateNewSurface(0, I_Width, I_Height, I_BitsPerPixel);

	long filesize = IO_FileSize(in);
	//from TRGTBM Control Zed (WROX)
	int line_len = (filesize - 18) / I_Height;
	//TODO: Check and control padding of pixel rows
	//int bytes_per_pixel = (I_BitsPerPixel + 7)/8;
	TRACE("Actual line len:%i", line_len);
	////SDL_LockSurface(image);

	unsigned char* imgptr = (unsigned char*)image->pixels;
	unsigned short* imgptr2 = (unsigned short*)imgptr;
	unsigned long* imgptr4 = (unsigned long*)imgptr;

	int I_Pitch, i, j;

	switch (I_BitsPerPixel)
	{
	case 15:
		I_Pitch = 2 * I_Width;
		for (i = I_Height - 1; i >= 0; i--)
			for (j = 0; j < I_Width; j++)
			{
				imgptr2[j + (i * I_Width)] = IO_ReadWORD(in);
			}
		break;
	case 24:
		I_Pitch = 3 * I_Width;
		for (i = I_Height - 1; i >= 0; i--)
			for (j = 0; j < I_Width; j++)
			{
				int j3 = j * 3;
				*(imgptr + (j3)+(i * I_Pitch) + 0) = IO_ReadBYTE(in);
				*(imgptr + (j3)+(i * I_Pitch) + 1) = IO_ReadBYTE(in);
				*(imgptr + (j3)+(i * I_Pitch) + 2) = IO_ReadBYTE(in);
			}
		break;
	case 32:
		I_Pitch = 4 * I_Width;
		for (i = I_Height - 1; i >= 0; i--)
			for (j = 0; j < I_Width; j++)
			{
				//*((unsigned long*)(imgptr + (4*j)+(I_Pitch*i))) = IO_ReadDWORD(in);
				imgptr4[j + (i * I_Width)] = IO_ReadDWORD(in);
			}
		break;
	default:
		TRACE("Unknown image depth");
		return NULL;
	}

	////SDL_UnlockSurface(image);

	return image;
}
//----------------------------------------------------------------------------//
//Function:   LoadBMP(FR_RWops* in)
//
//Purpose:   Loads a Windows / OS/2 bitmap
//
//Notes:
//
//----------------------------------------------------------------------------//
FR_Surface* LoadBMP(FR_RWops* in)
{
	char B, M;
	long I_Width, I_Height;
	short I_BitsPerPixel;
	long compress_type;
	long image_offset;
	FR_Surface* image;


	B = IO_ReadBYTE(in);
	M = IO_ReadBYTE(in);
	if (B != 'B' || M != 'M') {
		//TRACE("NOT A BITMAP FILE");
		return NULL;
	}
	long filesize = IO_ReadDWORD(in);
	//TRACE("FILESIZE: %lu",filesize);
	IO_ReadDWORD(in);//Reserved
	image_offset = IO_ReadDWORD(in);//Image offset from the beginning of the file
	IO_ReadDWORD(in);//Image header size (40 bytes)
	I_Width = IO_ReadDWORD(in);//Image width in pixels
	I_Height = IO_ReadDWORD(in);//Image height in pixels
	IO_ReadWORD(in);//# of planes (1)
	I_BitsPerPixel = IO_ReadWORD(in); //# of bits per pixel (1,4,8,24)
	if ((I_BitsPerPixel != 8) && (I_BitsPerPixel != 24))
	{
		//TRACE("Only handle 8 or 24 bit images:%i ",I_BitsPerPixel);
		return NULL;
	}
	compress_type = IO_ReadDWORD(in); //Compression type (0=uncompressed else RLE compress)
	if (0 != compress_type)
	{
		//TRACE("Unable to handle compressed images");
		return NULL;
	}
	IO_ReadDWORD(in);//compressed image size(bytes)
	IO_ReadDWORD(in);//h-res
	IO_ReadDWORD(in);//v-res
	IO_ReadDWORD(in);//# colors
	IO_ReadDWORD(in);//# important colors
	//TRACE("WIDTH:%i HEIGHT:%i DEPTH:%i",I_Width,I_Height,I_BitsPerPixel);
	//image = SDL_CreateRGBSurface(0,I_Width,I_Height,I_BitsPerPixel,0xFF0000,0x00FF00,0x0000FF,0x000000);
	image = CreateNewSurface(0, I_Width, I_Height, I_BitsPerPixel);

	if (I_BitsPerPixel < 24)
	{
		int num_pal_entry = (0x1 << I_BitsPerPixel);
		for (int i = 0; i < num_pal_entry; i++)
		{
			image->colors[i].blue = IO_ReadBYTE(in);
			image->colors[i].green = IO_ReadBYTE(in);
			image->colors[i].red = IO_ReadBYTE(in);
			image->colors[i].alpha = IO_ReadBYTE(in);
		}
	}
	//from TRGTBM Control Zed (WROX)
	int line_len = (filesize - image_offset) / I_Height;
	//TODO: Check and control padding of pixel rows
	//int bytes_per_pixel = (I_BitsPerPixel + 7)/8;
		//TRACE("Actual line len:%i",line_len);
		//SDL_LockSurface(image);
	unsigned char* imgptr = (unsigned char*)image->pixels;

	for (int i = I_Height - 1; i >= 0; i--) //copy pixels right side up
		if (8 == I_BitsPerPixel) {
			for (int j = 0; j < I_Width; j++)
				imgptr[j + (i * (1 * I_Width))] = IO_ReadBYTE(in);
		}
		else
		{
			int I_Pitch = 3 * I_Width;
			for (int j = 0; j < I_Width; j++) {
				int j3 = j * 3;
				*(imgptr + (j3)+(i * I_Pitch) + 0) = IO_ReadBYTE(in);
				*(imgptr + (j3)+(i * I_Pitch) + 1) = IO_ReadBYTE(in);
				*(imgptr + (j3)+(i * I_Pitch) + 2) = IO_ReadBYTE(in);
			}
		}
	//SDL_UnlockSurface(image);

	return image;
}
#endif
//
/*



*/
void SDL_OutOfMemory(void)
{
}

#define SDL_MAX_ERROR 1024

static char sdl_error_message[SDL_MAX_ERROR];

int SDL_SetError(const char* fmt, ...) 
{
	va_list args;
	va_start(args, fmt);

	// Format the error message into the static buffer
	vsnprintf(sdl_error_message, SDL_MAX_ERROR, fmt, args);

	va_end(args);

	// SDL_SetError always returns -1
	return -1;
}
/*
 * Change any previous mappings from/to the new surface format
 */
void SDL_FormatChanged(SDL_Surface* surface)
{
	static int format_version = 0;
	++format_version;
	if (format_version < 0) { /* It wrapped... */
		format_version = 1;
	}
	surface->format_version = format_version;
	//	SDL_InvalidateMap(surface->map);
}
/*
 * Free a previously allocated format structure
 */
void SDL_FreeFormat(SDL_PixelFormat* format)
{
	if (format) {
		if (format->palette) {
			if (format->palette->colors) {
				free(format->palette->colors);
			}
			free(format->palette);
		}
		free(format);
	}
}
/* Helper functions */
/*
 * Allocate a pixel format structure and fill it according to the given info.
 */
SDL_PixelFormat* SDL_AllocFormat(int bpp,
	Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask)
{
	SDL_PixelFormat* format;
	Uint32 mask;

	/* Allocate an empty pixel format structure */
	format = (SDL_PixelFormat*)malloc(sizeof(*format));
	if (format == NULL) {
		SDL_OutOfMemory();
		return(NULL);
	}
	memset(format, 0, sizeof(*format));
	format->alpha = SDL_ALPHA_OPAQUE;

	/* Set up the format */
	format->BitsPerPixel = bpp;
	format->BytesPerPixel = (bpp + 7) / 8;
	switch (bpp) {
	case 1:
		/* Create the 2 color black-white palette */
		format->palette = (SDL_Palette*)malloc(
			sizeof(SDL_Palette));
		if (format->palette == NULL) {
			SDL_FreeFormat(format);
			SDL_OutOfMemory();
			return(NULL);
		}
		(format->palette)->ncolors = 2;
		(format->palette)->colors = (SDL_Color*)malloc(
			(format->palette)->ncolors * sizeof(SDL_Color));
		if ((format->palette)->colors == NULL) {
			SDL_FreeFormat(format);
			SDL_OutOfMemory();
			return(NULL);
		}
		format->palette->colors[0].r = 0xFF;
		format->palette->colors[0].g = 0xFF;
		format->palette->colors[0].b = 0xFF;
		format->palette->colors[1].r = 0x00;
		format->palette->colors[1].g = 0x00;
		format->palette->colors[1].b = 0x00;
		format->Rloss = 8;
		format->Gloss = 8;
		format->Bloss = 8;
		format->Aloss = 8;
		format->Rshift = 0;
		format->Gshift = 0;
		format->Bshift = 0;
		format->Ashift = 0;
		format->Rmask = 0;
		format->Gmask = 0;
		format->Bmask = 0;
		format->Amask = 0;
		break;

	case 4:
		/* Create the 16 color VGA palette */
		format->palette = (SDL_Palette*)malloc(
			sizeof(SDL_Palette));
		if (format->palette == NULL) {
			SDL_FreeFormat(format);
			SDL_OutOfMemory();
			return(NULL);
		}
		(format->palette)->ncolors = 16;
		(format->palette)->colors = (SDL_Color*)malloc(
			(format->palette)->ncolors * sizeof(SDL_Color));
		if ((format->palette)->colors == NULL) {
			SDL_FreeFormat(format);
			SDL_OutOfMemory();
			return(NULL);
		}
		/* Punt for now, will this ever be used? */
		memset((format->palette)->colors, 0,
			(format->palette)->ncolors * sizeof(SDL_Color));

		/* Palettized formats have no mask info */
		format->Rloss = 8;
		format->Gloss = 8;
		format->Bloss = 8;
		format->Aloss = 8;
		format->Rshift = 0;
		format->Gshift = 0;
		format->Bshift = 0;
		format->Ashift = 0;
		format->Rmask = 0;
		format->Gmask = 0;
		format->Bmask = 0;
		format->Amask = 0;
		break;

	case 8:
		/* Create an empty 256 color palette */
		format->palette = (SDL_Palette*)malloc(
			sizeof(SDL_Palette));
		if (format->palette == NULL) {
			SDL_FreeFormat(format);
			SDL_OutOfMemory();
			return(NULL);
		}
		(format->palette)->ncolors = 256;
		(format->palette)->colors = (SDL_Color*)malloc(
			(format->palette)->ncolors * sizeof(SDL_Color));
		if ((format->palette)->colors == NULL) {
			SDL_FreeFormat(format);
			SDL_OutOfMemory();
			return(NULL);
		}
		memset((format->palette)->colors, 0,
			(format->palette)->ncolors * sizeof(SDL_Color));

		/* Palettized formats have no mask info */
		format->Rloss = 8;
		format->Gloss = 8;
		format->Bloss = 8;
		format->Aloss = 8;
		format->Rshift = 0;
		format->Gshift = 0;
		format->Bshift = 0;
		format->Ashift = 0;
		format->Rmask = 0;
		format->Gmask = 0;
		format->Bmask = 0;
		format->Amask = 0;
		break;

	default:
		/* No palette, just packed pixel info */
		format->palette = NULL;
		format->Rshift = 0;
		format->Rloss = 8;
		if (Rmask) {
			for (mask = Rmask; !(mask & 0x01); mask >>= 1)
				++format->Rshift;
			for (; (mask & 0x01); mask >>= 1)
				--format->Rloss;
		}
		format->Gshift = 0;
		format->Gloss = 8;
		if (Gmask) {
			for (mask = Gmask; !(mask & 0x01); mask >>= 1)
				++format->Gshift;
			for (; (mask & 0x01); mask >>= 1)
				--format->Gloss;
		}
		format->Bshift = 0;
		format->Bloss = 8;
		if (Bmask) {
			for (mask = Bmask; !(mask & 0x01); mask >>= 1)
				++format->Bshift;
			for (; (mask & 0x01); mask >>= 1)
				--format->Bloss;
		}
		format->Ashift = 0;
		format->Aloss = 8;
		if (Amask) {
			for (mask = Amask; !(mask & 0x01); mask >>= 1)
				++format->Ashift;
			for (; (mask & 0x01); mask >>= 1)
				--format->Aloss;
		}
		format->Rmask = Rmask;
		format->Gmask = Gmask;
		format->Bmask = Bmask;
		format->Amask = Amask;
		break;
	}
	/* Calculate some standard bitmasks, if necessary
	 * Note:  This could conflict with an alpha mask, if given.
	 */
	if ((bpp > 8) && !format->Rmask && !format->Gmask && !format->Bmask) {
		/* R-G-B */
		if (bpp > 24)
			bpp = 24;
		format->Rloss = 8 - (bpp / 3);
		format->Gloss = 8 - (bpp / 3) - (bpp % 3);
		format->Bloss = 8 - (bpp / 3);
		format->Rshift = ((bpp / 3) + (bpp % 3)) + (bpp / 3);
		format->Gshift = (bpp / 3);
		format->Bshift = 0;
		format->Rmask = ((0xFF >> format->Rloss) << format->Rshift);
		format->Gmask = ((0xFF >> format->Gloss) << format->Gshift);
		format->Bmask = ((0xFF >> format->Bloss) << format->Bshift);
	}
	return(format);
}
SDL_PixelFormat* SDL_ReallocFormat(SDL_Surface* surface, int bpp,
	Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask)
{
	if (surface->format) {
		SDL_FreeFormat(surface->format);
		//SDL_FormatChanged(surface);
	}
	surface->format = SDL_AllocFormat(bpp, Rmask, Gmask, Bmask, Amask);
	return surface->format;
}



static void SetPalette_logical(SDL_Surface* screen, SDL_Color* colors,
	int firstcolor, int ncolors)
{
	SDL_Palette* pal = screen->format->palette;


	if (colors != (pal->colors + firstcolor)) {
		memcpy(pal->colors + firstcolor, colors,
			ncolors * sizeof(*colors));
	}

	SDL_FormatChanged(screen);
}
/*
 * Sets a portion of the colormap for a given 8-bit surface.
 * 'flags' is one or both of:
 * SDL_LOGPAL  -- set logical palette, which controls how blits are mapped
 *                to/from the surface,
 * SDL_PHYSPAL -- set physical palette, which controls how pixels look on
 *                the screen
 * Only screens have physical palettes. Separate change of physical/logical
 * palettes is only possible if the screen has SDL_HWPALETTE set.
 *
 * The return value is 1 if all colours could be set as requested, and 0
 * otherwise.
 *
 * SDL_SetColors() is equivalent to calling this function with
 *     flags = (SDL_LOGPAL|SDL_PHYSPAL).
 */
 /*
  * Set the physical and/or logical colormap of a surface:
  * Only the screen has a physical colormap. It determines what is actually
  * sent to the display.
  * The logical colormap is used to map blits to/from the surface.
  * 'which' is one or both of SDL_LOGPAL, SDL_PHYSPAL
  *
  * Return nonzero if all colours were set as requested, or 0 otherwise.
  */
int SDL_SetPalette(SDL_Surface* screen, int which,
	SDL_Color* colors, int firstcolor, int ncolors)
{
	SDL_Palette* pal;
	int gotall;
	int palsize;

	//if ( ! current_video ) {
	//	return 0;
	//}
	//if ( screen != SDL_PublicSurface ) {
		/* only screens have physical palettes */
	which &= ~SDL_PHYSPAL;
	//} else if( (screen->flags & SDL_HWPALETTE) != SDL_HWPALETTE ) {
		/* hardware palettes required for split colormaps */
	//	which |= SDL_PHYSPAL | SDL_LOGPAL;
	//}

	/* Verify the parameters */
	pal = screen->format->palette;
	if (!pal) {
		return 0;	/* not a palettized surface */
	}
	gotall = 1;
	palsize = 1 << screen->format->BitsPerPixel;
	if (ncolors > (palsize - firstcolor)) {
		ncolors = (palsize - firstcolor);
		gotall = 0;
	}

	if (which & SDL_LOGPAL) {
		/*
		 * Logical palette change: The actual screen isn't affected,
		 * but the internal colormap is altered so that the
		 * interpretation of the pixel values (for blits etc) is
		 * changed.
		 */
		SetPalette_logical(screen, colors, firstcolor, ncolors);
	}

	return gotall;
}

/*
 * Sets a portion of the colormap for the given 8-bit surface.  If 'surface'
 * is not a palettized surface, this function does nothing, returning 0.
 * If all of the colors were set as passed to SDL_SetColors(), it will
 * return 1.  If not all the color entries were set exactly as given,
 * it will return 0, and you should look at the surface palette to
 * determine the actual color palette.
 *
 * When 'surface' is the surface associated with the current display, the
 * display colormap will be updated with the requested colors.  If
 * SDL_HWPALETTE was set in SDL_SetVideoMode() flags, SDL_SetColors()
 * will always return 1, and the palette is guaranteed to be set the way
 * you desire, even if the window colormap has to be warped or run under
 * emulation.
 */
int SDL_SetColors(SDL_Surface* screen,
	SDL_Color* colors, int firstcolor, int ncolors)
{

	return SDL_SetPalette(screen, SDL_LOGPAL | SDL_PHYSPAL,
		colors, firstcolor, ncolors);
}
/*
 * Calculate an 8-bit (3 red, 3 green, 2 blue) dithered palette of colors
 */
void SDL_DitherColors(SDL_Color* colors, int bpp)
{
	int i;
	if (bpp != 8)
		return;		/* only 8bpp supported right now */

	for (i = 0; i < 256; i++) {
		int r, g, b;
		/* map each bit field to the full [0, 255] interval,
			so 0 is mapped to (0, 0, 0) and 255 to (255, 255, 255) */
		r = i & 0xe0;
		r |= r >> 3 | r >> 6;
		colors[i].r = r;
		g = (i << 3) & 0xe0;
		g |= g >> 3 | g >> 6;
		colors[i].g = g;
		b = i & 0x3;
		b |= b << 2;
		b |= b << 4;
		colors[i].b = b;
	}
}
/*
 * Calculate the pad-aligned scanline width of a surface
 */
Uint16 SDL_CalculatePitch(SDL_Surface* surface)
{
	Uint16 pitch;

	/* Surface should be 4-byte aligned for speed */
	pitch = surface->w * surface->format->BytesPerPixel;
	switch (surface->format->BitsPerPixel) {
	case 1:
		pitch = (pitch + 7) / 8;
		break;
	case 4:
		pitch = (pitch + 1) / 2;
		break;
	default:
		break;
	}
	pitch = (pitch + 3) & ~3;	/* 4-byte aligning */
	return(pitch);
}
/*
 * Match an RGB value to a particular palette index
 */
Uint8 SDL_FindColor(SDL_Palette* pal, Uint8 r, Uint8 g, Uint8 b)
{
	/* Do colorspace distance matching */
	unsigned int smallest;
	unsigned int distance;
	int rd, gd, bd;
	int i;
	Uint8 pixel = 0;

	smallest = ~0;
	for (i = 0; i < pal->ncolors; ++i) {
		rd = pal->colors[i].r - r;
		gd = pal->colors[i].g - g;
		bd = pal->colors[i].b - b;
		distance = (rd * rd) + (gd * gd) + (bd * bd);
		if (distance < smallest) {
			pixel = i;
			if (distance == 0) { /* Perfect match! */
				break;
			}
			smallest = distance;
		}
	}
	return(pixel);
}

/* Find the opaque pixel value corresponding to an RGB triple */
Uint32 SDL_MapRGB(SDL_PixelFormat* format, Uint8 r, Uint8 g, Uint8 b)
{
	if (format->palette == NULL) {
		return (r >> format->Rloss) << format->Rshift
			| (g >> format->Gloss) << format->Gshift
			| (b >> format->Bloss) << format->Bshift
			| format->Amask;
	}
	else {
		return SDL_FindColor(format->palette, r, g, b);
	}
}

/* Find the pixel value corresponding to an RGBA quadruple */
Uint32 SDL_MapRGBA(SDL_PixelFormat* format, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
	if (format->palette == NULL) {
		return (r >> format->Rloss) << format->Rshift
			| (g >> format->Gloss) << format->Gshift
			| (b >> format->Bloss) << format->Bshift
			| ((a >> format->Aloss) << format->Ashift & format->Amask);
	}
	else {
		return SDL_FindColor(format->palette, r, g, b);
	}
}

void SDL_GetRGBA(Uint32 pixel, SDL_PixelFormat* fmt,
	Uint8* r, Uint8* g, Uint8* b, Uint8* a)
{
	if (fmt->palette == NULL) {
		/*
  * This makes sure that the result is mapped to the
  * interval [0..255], and the maximum value for each
  * component is 255. This is important to make sure
  * that white is indeed reported as (255, 255, 255),
  * and that opaque alpha is 255.
  * This only works for RGB bit fields at least 4 bit
  * wide, which is almost always the case.
  */
		unsigned v;
		v = (pixel & fmt->Rmask) >> fmt->Rshift;
		*r = (v << fmt->Rloss) + (v >> (8 - (fmt->Rloss << 1)));
		v = (pixel & fmt->Gmask) >> fmt->Gshift;
		*g = (v << fmt->Gloss) + (v >> (8 - (fmt->Gloss << 1)));
		v = (pixel & fmt->Bmask) >> fmt->Bshift;
		*b = (v << fmt->Bloss) + (v >> (8 - (fmt->Bloss << 1)));
		if (fmt->Amask) {
			v = (pixel & fmt->Amask) >> fmt->Ashift;
			*a = (v << fmt->Aloss) + (v >> (8 - (fmt->Aloss << 1)));
		}
		else {
			*a = SDL_ALPHA_OPAQUE;
		}
	}
	else {
		*r = fmt->palette->colors[pixel].r;
		*g = fmt->palette->colors[pixel].g;
		*b = fmt->palette->colors[pixel].b;
		*a = SDL_ALPHA_OPAQUE;
	}
}

void SDL_GetRGB(Uint32 pixel, SDL_PixelFormat* fmt, Uint8* r, Uint8* g, Uint8* b)
{
	if (fmt->palette == NULL) {
		/* the note for SDL_GetRGBA above applies here too */
		unsigned v;
		v = (pixel & fmt->Rmask) >> fmt->Rshift;
		*r = (v << fmt->Rloss) + (v >> (8 - (fmt->Rloss << 1)));
		v = (pixel & fmt->Gmask) >> fmt->Gshift;
		*g = (v << fmt->Gloss) + (v >> (8 - (fmt->Gloss << 1)));
		v = (pixel & fmt->Bmask) >> fmt->Bshift;
		*b = (v << fmt->Bloss) + (v >> (8 - (fmt->Bloss << 1)));
	}
	else {
		*r = fmt->palette->colors[pixel].r;
		*g = fmt->palette->colors[pixel].g;
		*b = fmt->palette->colors[pixel].b;
	}
}

/*
 * A function to calculate the intersection of two rectangles:
 * return true if the rectangles intersect, false otherwise
 */
static inline
SDL_bool SDL_IntersectRect(const SDL_Rect* A, const SDL_Rect* B, SDL_Rect* intersection)
{
	int Amin, Amax, Bmin, Bmax;

	/* Horizontal intersection */
	Amin = A->x;
	Amax = Amin + A->w;
	Bmin = B->x;
	Bmax = Bmin + B->w;
	if (Bmin > Amin)
		Amin = Bmin;
	intersection->x = Amin;
	if (Bmax < Amax)
		Amax = Bmax;
	intersection->w = Amax - Amin > 0 ? Amax - Amin : 0;

	/* Vertical intersection */
	Amin = A->y;
	Amax = Amin + A->h;
	Bmin = B->y;
	Bmax = Bmin + B->h;
	if (Bmin > Amin)
		Amin = Bmin;
	intersection->y = Amin;
	if (Bmax < Amax)
		Amax = Bmax;
	intersection->h = Amax - Amin > 0 ? Amax - Amin : 0;

	return static_cast<SDL_bool>(intersection->w && intersection->h);
}
/*
 * Set the clipping rectangle for a blittable surface
 */
SDL_bool SDL_SetClipRect(SDL_Surface* surface, const SDL_Rect* rect)
{
	SDL_Rect full_rect;

	/* Don't do anything if there's no surface to act on */
	if (!surface) {
		return SDL_FALSE;
	}

	/* Set up the full surface rectangle */
	full_rect.x = 0;
	full_rect.y = 0;
	full_rect.w = surface->w;
	full_rect.h = surface->h;

	/* Set the clipping rectangle */
	if (!rect) {
		surface->clip_rect = full_rect;
		return static_cast<SDL_bool>(1);
	}
	return SDL_IntersectRect(rect, &full_rect, &surface->clip_rect);
}
void SDL_GetClipRect(SDL_Surface* surface, SDL_Rect* rect)
{
	if (surface && rect) {
		*rect = surface->clip_rect;
	}
}

SDL_Surface* SDL_CreateRGBSurface
(Uint32 flags, int width, int height, int depth,
	Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask)
{

	SDL_Surface* surface;

	/* Make sure the size requested doesn't overflow our datatypes */
	/* Next time I write a library like SDL, I'll use int for size. :) */
	if (width >= 16384 || height >= 65536) {
		TRACE("Width or height is too large");
		return(NULL);
	}

	flags &= ~SDL_HWSURFACE;


	/* Allocate the surface */
	surface = (SDL_Surface*)malloc(sizeof(*surface));
	if (surface == NULL) {
		SDL_OutOfMemory();
		return(NULL);
	}
	surface->flags = SDL_SWSURFACE;

	surface->format = SDL_AllocFormat(depth, Rmask, Gmask, Bmask, Amask);
	if (surface->format == NULL) {
		free(surface);
		return(NULL);
	}
	if (Amask) {
		surface->flags |= SDL_SRCALPHA;
	}
	surface->w = width;
	surface->h = height;
	surface->pitch = SDL_CalculatePitch(surface);
	surface->pixels = NULL;
	surface->offset = 0;
	//surface->hwdata = NULL;
	surface->locked = 0;
	//surface->map = NULL;
	surface->unused1 = 0;
	SDL_SetClipRect(surface, NULL);
	SDL_FormatChanged(surface);

	/* Get the pixels */

	if (surface->w && surface->h) {
		surface->pixels = malloc(surface->h * surface->pitch);
		if (surface->pixels == NULL) {
			SDL_FreeSurface(surface);
			SDL_OutOfMemory();
			return(NULL);
		}
		/* This is important for bitmaps */
		memset(surface->pixels, 0, surface->h * surface->pitch);
	}

	/* Allocate an empty mapping */
	//surface->map = (struct SDL_BlitMap*)1;//SDL_AllocBlitMap(); PORT HACK- Set to true in case of a NULL test somewhere
	//if ( surface->map == NULL ) {
	//	SDL_FreeSurface(surface);
	//	return(NULL);
	//}

	/* The surface is ready to go */
	surface->refcount = 1;

	return(surface);
}
SDL_Surface* SDL_CreateRGBSurfaceFrom(void* pixels,
	int width, int height, int depth, int pitch,
	Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask)
{
	SDL_Surface* surface;

	surface = SDL_CreateRGBSurface(SDL_SWSURFACE, 0, 0, depth,
		Rmask, Gmask, Bmask, Amask);
	if (surface != NULL) {
		surface->flags |= SDL_PREALLOC;
		surface->pixels = pixels;
		surface->w = width;
		surface->h = height;
		surface->pitch = pitch;
		SDL_SetClipRect(surface, NULL);
	}
	return(surface);
}
/*
 * Set the color key in a blittable surface
 */
int SDL_SetColorKey(SDL_Surface* surface, Uint32 flag, Uint32 key)
{
	/* Sanity check the flag as it gets passed in */
	if (flag & SDL_SRCCOLORKEY) {
		if (flag & (SDL_RLEACCEL | SDL_RLEACCELOK)) {
			flag = (SDL_SRCCOLORKEY | SDL_RLEACCELOK);
		}
		else {
			flag = SDL_SRCCOLORKEY;
		}
	}
	else {
		flag = 0;
	}

	/* Optimize away operations that don't change anything */
	if ((flag == (surface->flags & (SDL_SRCCOLORKEY | SDL_RLEACCELOK))) &&
		(key == surface->format->colorkey)) {
		return(0);
	}



	if (flag) {


		surface->flags |= SDL_SRCCOLORKEY;
		surface->format->colorkey = key;


		surface->flags &= ~SDL_RLEACCELOK;

	}
	else {
		surface->flags &= ~(SDL_SRCCOLORKEY | SDL_RLEACCELOK);
		surface->format->colorkey = 0;
	}
	//SDL_InvalidateMap(surface->map);
	return(0);
}
/* This function sets the alpha channel of a surface */
int SDL_SetAlpha(SDL_Surface* surface, Uint32 flag, Uint8 value)
{
	Uint32 oldflags = surface->flags;
	Uint32 oldalpha = surface->format->alpha;

	/* Sanity check the flag as it gets passed in */
	if (flag & SDL_SRCALPHA) {
		if (flag & (SDL_RLEACCEL | SDL_RLEACCELOK)) {
			flag = (SDL_SRCALPHA | SDL_RLEACCELOK);
		}
		else {
			flag = SDL_SRCALPHA;
		}
	}
	else {
		flag = 0;
	}

	/* Optimize away operations that don't change anything */
	if ((flag == (surface->flags & (SDL_SRCALPHA | SDL_RLEACCELOK))) &&
		(!flag || value == oldalpha)) {
		return(0);
	}


	if (flag) {

		surface->flags |= SDL_SRCALPHA;
		surface->format->alpha = value;


		surface->flags &= ~SDL_RLEACCELOK;

	}
	else {
		surface->flags &= ~SDL_SRCALPHA;
		surface->format->alpha = SDL_ALPHA_OPAQUE;
	}

	return(0);
}
int SDL_SetAlphaChannel(SDL_Surface* surface, Uint8 value)
{
	int row, col;
	int offset;
	Uint8* buf;

	if ((surface->format->Amask != 0xFF000000) &&
		(surface->format->Amask != 0x000000FF)) {
		SDL_SetError("Unsupported surface alpha mask format");
		return -1;
	}

#if SDL_BYTEORDER == SDL_LIL_ENDIAN
	if (surface->format->Amask == 0xFF000000) {
		offset = 3;
	}
	else {
		offset = 0;
	}
#else
	if (surface->format->Amask == 0xFF000000) {
		offset = 0;
	}
	else {
		offset = 3;
	}
#endif /* Byte ordering */

	/* Quickly set the alpha channel of an RGBA or ARGB surface */
	if (SDL_MUSTLOCK(surface)) {
		if (SDL_LockSurface(surface) < 0) {
			return -1;
		}
	}
	row = surface->h;
	while (row--) {
		col = surface->w;
		buf = (Uint8*)surface->pixels + row * surface->pitch + offset;
		while (col--) {
			*buf = value;
			buf += 4;
		}
	}
	if (SDL_MUSTLOCK(surface)) {
		SDL_UnlockSurface(surface);
	}
	return 0;
}




/*
 * Lock a surface to directly access the pixels
 */
int SDL_LockSurface(SDL_Surface* surface)
{
	if (!surface->locked) {
		/* Perform the lock */
		/* This needs to be done here in case pixels changes value */
		surface->pixels = (Uint8*)surface->pixels + surface->offset;
	}

	/* Increment the surface lock count, for recursive locks */
	++surface->locked;

	/* Ready to go.. */
	return(0);
}
/*
 * Unlock a previously locked surface
 */
void SDL_UnlockSurface(SDL_Surface* surface)
{
	/* Only perform an unlock if we are locked */
	if (!surface->locked || (--surface->locked > 0)) {
		return;
	}

	/* Perform the unlock */
	surface->pixels = (Uint8*)surface->pixels - surface->offset;

}
int SDL_LowerBlit(SDL_Surface* src, SDL_Rect* srcrect,
	SDL_Surface* dst, SDL_Rect* dstrect);
/*
 * Convert a surface into the specified pixel format.
 */
SDL_Surface* SDL_ConvertSurface(SDL_Surface* surface,
	SDL_PixelFormat* format, Uint32 flags)
{
	SDL_Surface* convert;
	Uint32 colorkey = 0;
	Uint8 alpha = 0;
	Uint32 surface_flags;
	SDL_Rect bounds;

	/* Check for empty destination palette! (results in empty image) */
	if (format->palette != NULL) {
		int i;
		for (i = 0; i < format->palette->ncolors; ++i) {
			if ((format->palette->colors[i].r != 0) ||
				(format->palette->colors[i].g != 0) ||
				(format->palette->colors[i].b != 0))
				break;
		}
		if (i == format->palette->ncolors) {
			SDL_SetError("Empty destination palette");
			return(NULL);
		}
	}

	/* Only create hw surfaces with alpha channel if hw alpha blits
		are supported */
		//if(format->Amask != 0 && (flags & SDL_HWSURFACE)) {
		//	const SDL_VideoInfo *vi = SDL_GetVideoInfo();
		//	if(!vi || !vi->blit_hw_A)
		//		flags &= ~SDL_HWSURFACE;
		//}

		/* Create a new surface with the desired format */
	convert = SDL_CreateRGBSurface(flags,
		surface->w, surface->h, format->BitsPerPixel,
		format->Rmask, format->Gmask, format->Bmask, format->Amask);
	if (convert == NULL) {
		return(NULL);
	}

	/* Copy the palette if any */
	if (format->palette && convert->format->palette) {
		memcpy(convert->format->palette->colors,
			format->palette->colors,
			format->palette->ncolors * sizeof(SDL_Color));
		convert->format->palette->ncolors = format->palette->ncolors;
	}

	/* Save the original surface color key and alpha */
	surface_flags = surface->flags;
	if ((surface_flags & SDL_SRCCOLORKEY) == SDL_SRCCOLORKEY) {
		/* Convert colourkeyed surfaces to RGBA if requested */
		if ((flags & SDL_SRCCOLORKEY) != SDL_SRCCOLORKEY
			&& format->Amask) {
			surface_flags &= ~SDL_SRCCOLORKEY;
		}
		else {
			colorkey = surface->format->colorkey;
			SDL_SetColorKey(surface, 0, 0);
		}
	}
	if ((surface_flags & SDL_SRCALPHA) == SDL_SRCALPHA) {
		/* Copy over the alpha channel to RGBA if requested */
		if (format->Amask) {
			surface->flags &= ~SDL_SRCALPHA;
		}
		else {
			alpha = surface->format->alpha;
			SDL_SetAlpha(surface, 0, 0);
		}
	}

	/* Copy over the image data */
	bounds.x = 0;
	bounds.y = 0;
	bounds.w = surface->w;
	bounds.h = surface->h;

#if 1
	SDL_LowerBlit(surface, &bounds, convert, &bounds);
#endif

	/* Clean up the original surface, and update converted surface */
	if (convert != NULL) {
		SDL_SetClipRect(convert, &surface->clip_rect);
	}
	if ((surface_flags & SDL_SRCCOLORKEY) == SDL_SRCCOLORKEY) {
		Uint32 cflags = surface_flags & (SDL_SRCCOLORKEY | SDL_RLEACCELOK);
		if (convert != NULL) {
			Uint8 keyR, keyG, keyB;

			SDL_GetRGB(colorkey, surface->format, &keyR, &keyG, &keyB);
			SDL_SetColorKey(convert, cflags | (flags & SDL_RLEACCELOK),
				SDL_MapRGB(convert->format, keyR, keyG, keyB));
		}
		SDL_SetColorKey(surface, cflags, colorkey);
	}
	if ((surface_flags & SDL_SRCALPHA) == SDL_SRCALPHA) {
		Uint32 aflags = surface_flags & (SDL_SRCALPHA | SDL_RLEACCELOK);
		if (convert != NULL) {
			SDL_SetAlpha(convert, aflags | (flags & SDL_RLEACCELOK),
				alpha);
		}
		if (format->Amask) {
			surface->flags |= SDL_SRCALPHA;
		}
		else {
			SDL_SetAlpha(surface, aflags, alpha);
		}
	}

	/* We're ready to go! */
	return(convert);
}

/*
 * Free a surface created by the above function.
 */
void SDL_FreeSurface(SDL_Surface* surface)
{
	/* Free anything that's not NULL, and not the screen surface */
	if ((surface == NULL)) {
		return;
	}
	if (--surface->refcount > 0) {
		return;
	}
	while (surface->locked > 0) {
		SDL_UnlockSurface(surface);
	}
	//if ( (surface->flags & SDL_RLEACCEL) == SDL_RLEACCEL ) {
	//        SDL_UnRLESurface(surface, 0);
	//}
	if (surface->format) {
		SDL_FreeFormat(surface->format);
		surface->format = NULL;
	}
	//if ( surface->map != NULL ) {
	//	SDL_FreeBlitMap(surface->map);
	//	surface->map = NULL;
	//}
	//if ( surface->hwdata ) {
	//	SDL_VideoDevice *video = current_video;
	//	SDL_VideoDevice *this  = current_video;
	//	video->FreeHWSurface(this, surface);
	//}
	if (surface->pixels &&
		((surface->flags & SDL_PREALLOC) != SDL_PREALLOC)) {
		free(surface->pixels);
	}
	free(surface);
#ifdef CHECK_LEAKS
	--surfaces_allocated;
#endif
}
//Convert both to 32 bits surface and send back to PortBlit for blitting
int ConvertBlit(SDL_Surface* src, SDL_Rect* srcrect,
	SDL_Surface* dst, SDL_Rect* dstrect)
{
	//TRACE("CONVERT BLT FAILED");
	//returns Returns 1 if blit was performed, 0 otherwise, or -1 if an error occured.
	int res = SDL_gfxBlitRGBA(src, srcrect, dst, dstrect);//DO a slow blit that converts formats on the fly
	if (res == -1) return -1;
	return 0;
}

//Return -1 on error else 0
int PortBlit(SDL_Surface* src, SDL_Rect* srcrect,
	SDL_Surface* dst, SDL_Rect* dstrect)
{
	//if(src->format->BitsPerPixel == dst->format->BitsPerPixel)
	//if(FORMAT_EQUAL(src->format,dst->format))
	//NOTE: FORMAT_EQUAL is a bit too picky for us (compares color masks).
	if (src->format->BitsPerPixel == dst->format->BitsPerPixel)
	{
		SDL_SoftBlit(src, srcrect, dst, dstrect);
	}
	else
		return ConvertBlit(src, srcrect, dst, dstrect);
	return 0;
}
/*
 * Set up a blit between two surfaces -- split into three parts:
 * The upper part, SDL_UpperBlit(), performs clipping and rectangle
 * verification.  The lower part is a pointer to a low level
 * accelerated blitting function.
 *
 * These parts are separated out and each used internally by this
 * library in the optimimum places.  They are exported so that if
 * you know exactly what you are doing, you can optimize your code
 * by calling the one(s) you need.
 */
int SDL_LowerBlit(SDL_Surface* src, SDL_Rect* srcrect,
	SDL_Surface* dst, SDL_Rect* dstrect)
{
#if 1
	//SDL_blit do_blit;
	//SDL_Rect hw_srcrect;
	//SDL_Rect hw_dstrect;

	/* Check to make sure the blit mapping is valid */
	//if ( (src->map->dst != dst) ||
	 //         (src->map->dst->format_version != src->map->format_version) ) {
	//	if ( SDL_MapSurface(src, dst) < 0 ) {
	//		return(-1);
	//	}
	//}

	/* Figure out which blitter to use */
	//if ( (src->flags & SDL_HWACCEL) == SDL_HWACCEL ) {
	//	if ( src == SDL_VideoSurface ) {
	//		hw_srcrect = *srcrect;
	//		hw_srcrect.x += current_video->offset_x;
	//		hw_srcrect.y += current_video->offset_y;
	//		srcrect = &hw_srcrect;
	//	}
	//	if ( dst == SDL_VideoSurface ) {
	//		hw_dstrect = *dstrect;
	//		hw_dstrect.x += current_video->offset_x;
	//		hw_dstrect.y += current_video->offset_y;
	//		dstrect = &hw_dstrect;
	//	}
	//	do_blit = src->map->hw_blit;
	//} else {
	//	do_blit = src->map->sw_blit;
	//}
	//return(do_blut(src, srcrect, dst, dstrect));
	return(PortBlit(src, srcrect, dst, dstrect));
#else
	return 0;
#endif

}


int SDL_UpperBlit(SDL_Surface* src, SDL_Rect* srcrect,
	SDL_Surface* dst, SDL_Rect* dstrect)
{
	SDL_Rect fulldst;
	int srcx, srcy, w, h;

	/* Make sure the surfaces aren't locked */
	if (!src || !dst) {
		SDL_SetError("SDL_UpperBlit: passed a NULL surface");
		return(-1);
	}
	if (src->locked || dst->locked) {
		SDL_SetError("Surfaces must not be locked during blit");
		return(-1);
	}

	/* If the destination rectangle is NULL, use the entire dest surface */
	if (dstrect == NULL) {
		fulldst.x = fulldst.y = 0;
		dstrect = &fulldst;
	}

	/* clip the source rectangle to the source surface */
	if (srcrect) {
		int maxw, maxh;

		srcx = srcrect->x;
		w = srcrect->w;
		if (srcx < 0) {
			w += srcx;
			dstrect->x -= srcx;
			srcx = 0;
		}
		maxw = src->w - srcx;
		if (maxw < w)
			w = maxw;

		srcy = srcrect->y;
		h = srcrect->h;
		if (srcy < 0) {
			h += srcy;
			dstrect->y -= srcy;
			srcy = 0;
		}
		maxh = src->h - srcy;
		if (maxh < h)
			h = maxh;

	}
	else {
		srcx = srcy = 0;
		w = src->w;
		h = src->h;
	}

	/* clip the destination rectangle against the clip rectangle */
	{
		SDL_Rect* clip = &dst->clip_rect;
		int dx, dy;

		dx = clip->x - dstrect->x;
		if (dx > 0) {
			w -= dx;
			dstrect->x += dx;
			srcx += dx;
		}
		dx = dstrect->x + w - clip->x - clip->w;
		if (dx > 0)
			w -= dx;

		dy = clip->y - dstrect->y;
		if (dy > 0) {
			h -= dy;
			dstrect->y += dy;
			srcy += dy;
		}
		dy = dstrect->y + h - clip->y - clip->h;
		if (dy > 0)
			h -= dy;
	}

	if (w > 0 && h > 0) {
		SDL_Rect sr;
		sr.x = srcx;
		sr.y = srcy;
		sr.w = dstrect->w = w;
		sr.h = dstrect->h = h;
		return SDL_LowerBlit(src, &sr, dst, dstrect);
	}
	dstrect->w = dstrect->h = 0;
	return 0;
}

#define SDL_FALLTHROUGH do {} while (0) /* fallthrough */
// Note that memset() is a byte assignment and this is a 32-bit assignment, so they're not directly equivalent.
void* SDL_memset4(void* dst, Uint32 val, size_t dwords)
{
#if defined(__APPLE__) && defined(HAVE_STRING_H)
	memset_pattern4(dst, &val, dwords * 4);
#elif defined(__GNUC__) && defined(__i386__)
	int u0, u1, u2;
	__asm__ __volatile__(
		"cld \n\t"
		"rep ; stosl \n\t"
		: "=&D"(u0), "=&a"(u1), "=&c"(u2)
		: "0"(dst), "1"(val), "2"(SDL_static_cast(Uint32, dwords))
		: "memory");
#else
	size_t _n = (dwords + 3) / 4;
	Uint32* _p = static_cast<Uint32*>(dst);
	Uint32 _val = (val);
	if (dwords == 0) {
		return dst;
	}
	switch (dwords % 4) {
	case 0:
		do {
			*_p++ = _val;
			SDL_FALLTHROUGH;
	case 3:
		*_p++ = _val;
		SDL_FALLTHROUGH;
	case 2:
		*_p++ = _val;
		SDL_FALLTHROUGH;
	case 1:
		*_p++ = _val;
		} while (--_n);
	}
#endif
	return dst;
}
static void SDL_FillRect1(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	int n;
	Uint8* p = NULL;

	while (h--) {
		n = w;
		p = pixels;

		if (n > 3) {
			switch ((uintptr_t)p & 3) {
			case 1:
				*p++ = (Uint8)color;
				--n;
				SDL_FALLTHROUGH;
			case 2:
				*p++ = (Uint8)color;
				--n;
				SDL_FALLTHROUGH;
			case 3:
				*p++ = (Uint8)color;
				--n;
			}
			SDL_memset4(p, color, (n >> 2));
		}
		if (n & 3) {
			p += (n & ~3);
			switch (n & 3) {
			case 3:
				*p++ = (Uint8)color;
				SDL_FALLTHROUGH;
			case 2:
				*p++ = (Uint8)color;
				SDL_FALLTHROUGH;
			case 1:
				*p++ = (Uint8)color;
			}
		}
		pixels += pitch;
	}
}

static void SDL_FillRect2(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	int n;
	Uint16* p = NULL;

	while (h--) {
		n = w;
		p = (Uint16*)pixels;

		if (n > 1) {
			if ((uintptr_t)p & 2) {
				*p++ = (Uint16)color;
				--n;
			}
			SDL_memset4(p, color, (n >> 1));
		}
		if (n & 1) {
			p[n - 1] = (Uint16)color;
		}
		pixels += pitch;
	}
}

static void SDL_FillRect3(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
#if SDL_BYTEORDER == SDL_LIL_ENDIAN
	Uint8 b1 = (Uint8)(color & 0xFF);
	Uint8 b2 = (Uint8)((color >> 8) & 0xFF);
	Uint8 b3 = (Uint8)((color >> 16) & 0xFF);
#elif SDL_BYTEORDER == SDL_BIG_ENDIAN
	Uint8 b1 = (Uint8)((color >> 16) & 0xFF);
	Uint8 b2 = (Uint8)((color >> 8) & 0xFF);
	Uint8 b3 = (Uint8)(color & 0xFF);
#endif
	int n;
	Uint8* p = NULL;

	while (h--) {
		n = w;
		p = pixels;

		while (n--) {
			*p++ = b1;
			*p++ = b2;
			*p++ = b3;
		}
		pixels += pitch;
	}
}

static void SDL_FillRect4(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	while (h--) {
		SDL_memset4(pixels, color, w);
		pixels += pitch;
	}
}

SDL_bool SDL_RectEmpty(const SDL_Rect* r) {
	return (!r || r->w <= 0 || r->h <= 0) ? SDL_TRUE : SDL_FALSE;
}

int SDL_FillRects(SDL_Surface* dst, const SDL_Rect* rects, int count, Uint32 color);
/*
 * This function performs a fast fill of the given rectangle with 'color'
 */
int SDL_FillRect(SDL_Surface* dst, const SDL_Rect* rect, Uint32 color)
{
	if (!dst) {
		//return SDL_InvalidParamError("SDL_FillRect(): dst");
		return SDL_SetError("Parameter '%s' is invalid", "SDL_FillRect(): dst");
	}

	/* If 'rect' == NULL, then fill the whole surface */
	if (!rect) {
		rect = &dst->clip_rect;
		/* Don't attempt to fill if the surface's clip_rect is empty */
		if (SDL_RectEmpty(rect)) {
			return 0;
		}
	}

	return SDL_FillRects(dst, rect, 1, color);
}

#ifdef SDL_ARM_NEON_BLITTERS
void FillRect8ARMNEONAsm(int32_t w, int32_t h, uint8_t* dst, int32_t dst_stride, uint8_t src);
void FillRect16ARMNEONAsm(int32_t w, int32_t h, uint16_t* dst, int32_t dst_stride, uint16_t src);
void FillRect32ARMNEONAsm(int32_t w, int32_t h, uint32_t* dst, int32_t dst_stride, uint32_t src);

static void fill_8_neon(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	FillRect8ARMNEONAsm(w, h, (uint8_t*)pixels, pitch >> 0, color);
	return;
}

static void fill_16_neon(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	FillRect16ARMNEONAsm(w, h, (uint16_t*)pixels, pitch >> 1, color);
	return;
}

static void fill_32_neon(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	FillRect32ARMNEONAsm(w, h, (uint32_t*)pixels, pitch >> 2, color);
	return;
}
#endif

#ifdef SDL_ARM_SIMD_BLITTERS
void FillRect8ARMSIMDAsm(int32_t w, int32_t h, uint8_t* dst, int32_t dst_stride, uint8_t src);
void FillRect16ARMSIMDAsm(int32_t w, int32_t h, uint16_t* dst, int32_t dst_stride, uint16_t src);
void FillRect32ARMSIMDAsm(int32_t w, int32_t h, uint32_t* dst, int32_t dst_stride, uint32_t src);

static void fill_8_simd(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	FillRect8ARMSIMDAsm(w, h, (uint8_t*)pixels, pitch >> 0, color);
	return;
}

static void fill_16_simd(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	FillRect16ARMSIMDAsm(w, h, (uint16_t*)pixels, pitch >> 1, color);
	return;
}

static void fill_32_simd(Uint8* pixels, int pitch, Uint32 color, int w, int h)
{
	FillRect32ARMSIMDAsm(w, h, (uint32_t*)pixels, pitch >> 2, color);
	return;
}
#endif

int SDL_FillRects(SDL_Surface* dst, const SDL_Rect* rects, int count, Uint32 color)
{
	SDL_Rect clipped;
	Uint8* pixels;
	const SDL_Rect* rect;
	void (*fill_function)(Uint8 * pixels, int pitch, Uint32 color, int w, int h) = NULL;
	int i;

	if (!dst) {
		return SDL_SetError("Parameter '%s' is invalid", "SDL_FillRects(): dst");
	}

	/* Nothing to do */
	if (dst->w == 0 || dst->h == 0) {
		return 0;
	}

	/* Perform software fill */
	if (!dst->pixels) {
		return SDL_SetError("SDL_FillRects(): You must lock the surface");
	}

	if (!rects) {
		//return SDL_InvalidParamError("SDL_FillRects(): rects");
		return SDL_SetError("Parameter '%s' is invalid", "SDL_FillRects(): rects");
	}

	/* This function doesn't usually work on surfaces < 8 bpp
	 * Except: support for 4bits, when filling full size.
	 */
	if (dst->format->BitsPerPixel < 8) {
		if (count == 1) {
			const SDL_Rect* r = &rects[0];
			if (r->x == 0 && r->y == 0 && r->w == dst->w && r->h == dst->h) {
				if (dst->format->BitsPerPixel == 4) {
					Uint8 b = (((Uint8)color << 4) | (Uint8)color);
					memset(dst->pixels, b, (size_t)dst->h * dst->pitch);
					return 1;
				}
			}
		}
		return SDL_SetError("SDL_FillRects(): Unsupported surface format");
	}

#ifdef SDL_ARM_NEON_BLITTERS
	if (SDL_HasNEON() && dst->format->BytesPerPixel != 3 && !fill_function) {
		switch (dst->format->BytesPerPixel) {
		case 1:
			fill_function = fill_8_neon;
			break;
		case 2:
			fill_function = fill_16_neon;
			break;
		case 4:
			fill_function = fill_32_neon;
			break;
		}
	}
#endif
#ifdef SDL_ARM_SIMD_BLITTERS
	if (SDL_HasARMSIMD() && dst->format->BytesPerPixel != 3 && !fill_function) {
		switch (dst->format->BytesPerPixel) {
		case 1:
			fill_function = fill_8_simd;
			break;
		case 2:
			fill_function = fill_16_simd;
			break;
		case 4:
			fill_function = fill_32_simd;
			break;
		}
	}
#endif

	if (!fill_function) {
		switch (dst->format->BytesPerPixel) {
		case 1:
		{
			color |= (color << 8);
			color |= (color << 16);
#ifdef __SSE__
			if (SDL_HasSSE()) {
				fill_function = SDL_FillRect1SSE;
				break;
			}
#endif
			fill_function = SDL_FillRect1;
			break;
		}

		case 2:
		{
			color |= (color << 16);
#ifdef __SSE__
			if (SDL_HasSSE()) {
				fill_function = SDL_FillRect2SSE;
				break;
			}
#endif
			fill_function = SDL_FillRect2;
			break;
		}

		case 3:
			/* 24-bit RGB is a slow path, at least for now. */
		{
			fill_function = SDL_FillRect3;
			break;
		}

		case 4:
		{
#ifdef __SSE__
			if (SDL_HasSSE()) {
				fill_function = SDL_FillRect4SSE;
				break;
			}
#endif
			fill_function = SDL_FillRect4;
			break;
		}

		default:
			return SDL_SetError("Unsupported pixel format");
		}
	}

	for (i = 0; i < count; ++i) {
		rect = &rects[i];
		/* Perform clipping */
		if (!SDL_IntersectRect(rect, &dst->clip_rect, &clipped)) {
			continue;
		}
		rect = &clipped;

		pixels = (Uint8*)dst->pixels + rect->y * dst->pitch +
			rect->x * dst->format->BytesPerPixel;

		fill_function(pixels, dst->pitch, color, rect->w, rect->h);
	}

	/* We're done! */
	return 0;
}