#pragma once
//Disable conversion from 'type1' to 'type2',possible loss of data
//Disable signed/unsigned mismatch
//Disable unreferenced local variable
#pragma warning( disable : 4244 4018 4101)
/* Set up for C function definitions, even when using C++ */
#ifdef __cplusplus
extern "C" {
#endif

	typedef unsigned long  Uint32;
	typedef long           Sint32;
	typedef unsigned short Uint16;
	typedef signed short   Sint16;
	typedef unsigned char  Uint8;
	typedef signed char    Sint8;

	typedef void* Pvoid;

	typedef struct RBGA_TYPE {
		Uint8 blue;
		Uint8 green;
		Uint8 red;
		Uint8 alpha;
	}glRBGA;

	//NOTE: All font data and size are hardcoded(Trans: Do not change anything)

	typedef struct tag_fontinfo {
		int xskip, yskip;//default skip
		Uint8* skip;//specific skip
	}FONT_INFO;

	typedef struct {
		long x, y, w, h;
	}FR_Rect;

	/* Basic data types */
	typedef enum {
		SDL_FALSE = 0,
		SDL_TRUE = 1
	} SDL_bool;

	/* Transparency definitions: These define alpha as the opacity of a surface */
#define SDL_ALPHA_OPAQUE 255
#define SDL_ALPHA_TRANSPARENT 0

	typedef struct SDL_FRect
	{
		float x;
		float y;
		float w;
		float h;
	} SDL_FRect;

/* Useful data types */
	typedef struct SDL_Rect {
		Sint16 x, y;
		Uint16 w, h;
	} SDL_Rect;

	typedef struct SDL_Color {
		Uint8 r;
		Uint8 g;
		Uint8 b;
		Uint8 unused;
	} SDL_Color;
#define SDL_Colour SDL_Color

	typedef struct SDL_Palette {
		int       ncolors;
		SDL_Color* colors;
	} SDL_Palette;

	/* Everything in the pixel format structure is read-only */
	typedef struct SDL_PixelFormat {
		SDL_Palette* palette;
		Uint8  BitsPerPixel;
		Uint8  BytesPerPixel;
		Uint8  Rloss;
		Uint8  Gloss;
		Uint8  Bloss;
		Uint8  Aloss;
		Uint8  Rshift;
		Uint8  Gshift;
		Uint8  Bshift;
		Uint8  Ashift;
		Uint32 Rmask;
		Uint32 Gmask;
		Uint32 Bmask;
		Uint32 Amask;

		/* RGB color key information */
		Uint32 colorkey;
		/* Alpha value information (per-surface alpha) */
		Uint8  alpha;
	} SDL_PixelFormat;

	/* This structure should be treated as read-only, except for 'pixels',
		which, if not NULL, contains the raw pixel data for the surface.
	*/
	typedef struct SDL_Surface {
		Uint32 flags;				/* Read-only */
		SDL_PixelFormat* format;		/* Read-only */
		int w, h;				/* Read-only */
		Uint16 pitch;				/* Read-only */
		void* pixels;				/* Read-write */
		int offset;				/* Private */

		/* Hardware-specific surface info */
		//struct private_hwdata *hwdata;

		/* clipping information */
		SDL_Rect clip_rect;			/* Read-only */
		Uint32 unused1;				/* for binary compatibility */

		/* Allow recursive locks */
		Uint32 locked;				/* Private */

		/* info for fast blit mapping to other surfaces */
		//struct SDL_BlitMap *map;		/* Private */

		/* format version, bumped at every change to invalidate blit maps */
		unsigned int format_version;		/* Private */

		/* Reference count -- used when freeing surface */
		int refcount;				/* Read-mostly */
	} SDL_Surface;

	//Structure to load pixel data into
	//Based on SDL's SDL_Surface structure (www.libsdl.org)
	typedef struct {
		Uint32 flags;                           /* Read-only */
		//SDL_PixelFormat *format;                /* Read-only */
		Uint8  BitsPerPixel;
		Uint8  BytesPerPixel;
		int w, h;                               /* Read-only */
		Uint16 pitch;                           /* Read-only */
		void* pixels;                           /* Read-write */
		//PORT
		SDL_PixelFormat* format;		/* Read-only */
		int offset;				/* Private */
		//END PORT
		  /* clipping information */
		FR_Rect clip_rect;                     /* Read-only */
		glRBGA* colors; //for paletted images
	}FR_Surface;

	//FOR SPINED PORT OF SDL_GFX LIBRARY
	//Ripped from various SDL header files

	/* The two types of endianness */
#define SDL_LIL_ENDIAN	1234
#define SDL_BIG_ENDIAN	4321

#define SDL_BYTEORDER	SDL_LIL_ENDIAN


/* These are the currently supported flags for the SDL_surface */
/* Available for SDL_CreateRGBSurface() or SDL_SetVideoMode() */
#define SDL_SWSURFACE	0x00000000	/* Surface is in system memory */
#define SDL_HWSURFACE	0x00000001	/* Surface is in video memory */
#define SDL_ASYNCBLIT	0x00000004	/* Use asynchronous blits if possible */
/* Available for SDL_SetVideoMode() */
#define SDL_ANYFORMAT	0x10000000	/* Allow any video depth/pixel-format */
#define SDL_HWPALETTE	0x20000000	/* Surface has exclusive palette */
#define SDL_DOUBLEBUF	0x40000000	/* Set up double-buffered video mode */
#define SDL_FULLSCREEN	0x80000000	/* Surface is a full screen display */
#define SDL_OPENGL      0x00000002      /* Create an OpenGL rendering context */
#define SDL_OPENGLBLIT	0x0000000A	/* Create an OpenGL rendering context and use it for blitting */
#define SDL_RESIZABLE	0x00000010	/* This video mode may be resized */
#define SDL_NOFRAME	0x00000020	/* No window caption or edge frame */
/* Used internally (read-only) */
#define SDL_HWACCEL	0x00000100	/* Blit uses hardware acceleration */
#define SDL_SRCCOLORKEY	0x00001000	/* Blit uses a source color key */
#define SDL_RLEACCELOK	0x00002000	/* Private flag */
#define SDL_RLEACCEL	0x00004000	/* Surface is RLE encoded */
#define SDL_SRCALPHA	0x00010000	/* Blit uses source alpha blending */
#define SDL_PREALLOC	0x01000000	/* Surface uses preallocated memory */

/* flags for SDL_SetPalette() */
#define SDL_LOGPAL 0x01
#define SDL_PHYSPAL 0x02

#define SDL_BlitSurface SDL_UpperBlit
	int SDL_UpperBlit(SDL_Surface* src, SDL_Rect* srcrect,
		SDL_Surface* dst, SDL_Rect* dstrect);
	int SDL_SetAlpha(SDL_Surface* surface, Uint32 flag, Uint8 value);
	int SDL_SetColorKey(SDL_Surface* surface, Uint32 flag, Uint32 key);
	/*
	* SDL_LockSurface() returns 0, or -1 if the surface couldn't be locked.
	*/
	int SDL_LockSurface(SDL_Surface* surface);
	void SDL_UnlockSurface(SDL_Surface* surface);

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
	int SDL_SetColors(SDL_Surface* surface,
		SDL_Color* colors, int firstcolor, int ncolors);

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
	int SDL_SetPalette(SDL_Surface* surface, int flags,
		SDL_Color* colors, int firstcolor,
		int ncolors);

	/*
	 * Maps an RGB triple to an opaque pixel value for a given pixel format
	 */
	Uint32 SDL_MapRGB
	(SDL_PixelFormat* format, Uint8 r, Uint8 g, Uint8 b);

	/*
	 * Maps an RGBA quadruple to a pixel value for a given pixel format
	 */
	Uint32 SDL_MapRGBA(SDL_PixelFormat* format,
		Uint8 r, Uint8 g, Uint8 b, Uint8 a);

	/*
	 * Maps a pixel value into the RGB components for a given pixel format
	 */
	void SDL_GetRGB(Uint32 pixel, SDL_PixelFormat* fmt,
		Uint8* r, Uint8* g, Uint8* b);

	/*
	 * Maps a pixel value into the RGBA components for a given pixel format
	 */
	void SDL_GetRGBA(Uint32 pixel, SDL_PixelFormat* fmt,
		Uint8* r, Uint8* g, Uint8* b, Uint8* a);

	//
	//
	//
	/* Evaluates to true if the surface needs to be locked before access */
#define SDL_MUSTLOCK(surface)	\
  (surface->offset ||		\
  ((surface->flags & (SDL_HWSURFACE|SDL_ASYNCBLIT|SDL_RLEACCEL)) != 0))
//
#define SDL_AllocSurface    SDL_CreateRGBSurface
	SDL_Surface* SDL_CreateRGBSurface
	(Uint32 flags, int width, int height, int depth,
		Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask);
	SDL_Surface* SDL_CreateRGBSurfaceFrom(void* pixels,
		int width, int height, int depth, int pitch,
		Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask);
	void SDL_FreeSurface(SDL_Surface* surface);


	FR_Surface* CreateNewSurface(Uint32 flags, int I_Width, int I_Height, int I_BitsPerPixel);
	void FreeFR_Surface(FR_Surface* surf);
	int SDL_SetError(const char* fmt, ...);
	int SDL_FillRect(SDL_Surface* dst, const SDL_Rect* rect, Uint32 color);
	/* Ends C function definitions when using C++ */
#ifdef __cplusplus
};
#endif
