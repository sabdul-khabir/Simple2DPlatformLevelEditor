#pragma once
#include "WindowsHelper.h"
#include "SharedPlatformCode.h"
#include <tchar.h>
#include <deque>
#include "SimpleRenderSDL.h"
#include <D2d1_1helper.h>

// Editor modes
typedef enum {
	EM_Unknown = 0,
	EM_Select = 1,
	EM_NewGeom = 2,
	EM_NewObject = 3
} EditMode;

// Selection modes
typedef enum {
	SM_Unknown = 0,
	SM_Move = 1,
	SM_Scale = 2,
	SM_Rotate = 3,
	SM_Skew = 4
} SelMode;

// Actions
typedef enum {
	AT_Unknown = 0,
	AT_New = 1,
	AT_Load = 2,
	AT_Save = 3
} ActionType;

// Edit options buttons
typedef enum {
	EO_Unknown = 0,
	EO_Grid = 1
} EditOptions;

// Creation and editing constraints for each platform type
struct SurfaceConstraints {

	// Surface name
	TCHAR name[100];

	// Minimum dimensions and expansion step size
	int stepX, stepY;

	// Maximum dimensions
	int maxX, maxY;

	// Default scale factor
	float scaleX, scaleY;

	// Allow rotation
	bool allowRotate;

	// Allow scale
	bool allowScale;

	// Allow skew
	bool allowSkew;

	// Allow the surface type to be changed to a different type
	bool allowChangeFrom;

	// Allow the surface type of another geometry to be changed to this type
	bool allowChangeTo;
	void Reset(void)
	{
		memset(name, 0, sizeof(TCHAR) * 100);
		stepX = stepY = 0;
		maxX = maxY = 0;
		scaleX = scaleY = 1.0f;
		allowRotate = false;
		allowScale = false;
		allowSkew = false;
		allowChangeFrom = false;
		allowChangeTo = false;

	}
};

// Properties of each platform type
struct Surface {

	// The image to use as a tile
	ImageBrushSDL tile;
};


// An individual platform or surface
struct Platform {

	// The geometry (shape) of the surface
	SimpleGeometry geom;

	// The geometry description of the surface
	// This is the stuff that's saved and encapsulates everything in Platform in numerical format
	GeometryDefinition def;
};

// Main application class
class SimpleEditorProgram : public SimpleRenderSDL
{
	void Invalidate(void);
	int ResolutionX;
	int ResolutionY;
	//Limit

	void CalculateSafeDrawArea(void);
	void PositionPropertiesWindow(void);
	char draw_str_buf[1024];
	char mouse_geo_info_buf[1024];
	char mouse_geo_info_buf2[1024];
	char mode_change_info_buf[1024];
	char debug_info_buf[1024];
	bool draw_debug_text;
public:

	void Init(HWND, HINSTANCE);
	void Close(void);

	// API entry points
	bool SetupResources();
	void DrawScene();

	// Window events
	bool OnMouseButton(UINT message, int x, int y, WPARAM flags);
	bool OnMouseMove(int x, int y, WPARAM flags);
	bool OnKeyDown(int vkey, unsigned int flags, bool prev);
	bool OnWindowsMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
	bool OnWindowResize(unsigned int width, unsigned int height, bool finishedResize);
	bool OnPaint(HDC hdc);
	bool Notify(LPNMHDR pNMHDR);
	void DebugLoop(int state);

	// Shared code base
	SharedTools sharedTools;

	// Platform type definitions
	Surface surfaces[SurfaceTypes];

	// Platform type editing constraints
	SurfaceConstraints constraints[SurfaceTypes];

	// The sprite to use for the player
	ImageSDL player;

	// The background and 'mediumground' images
	ImageSDL background;
	ImageSDL mediumground;

	// All the landscape objects (platforms and walls)
	std::deque<Platform> worldObjects;

	// The player's starting position in the level (top-left co-ordinate of sprite)
	float playerStartX, playerStartY;

	// The backgrounds to use
	TCHAR backgroundFilename[1000];
	TCHAR mediumgroundFilename[1000];

	// The width and height of the player sprite
	int playerW, playerH;

	// How far the window is scrolled from the world origin
	int scrollX, scrollY;

	// The currently selected geometry
	Platform* selectedGeom;
	std::deque<Platform>::iterator selectedGeomIt;

	// Helper function to select/de-select geometry
	void SelectGeometry(std::deque<Platform>::iterator selectedGeomIt);

	// Set if the player is currently selected
	bool selectedPlayer;

	// Toolbars
	HWND hwndMainRebar;

	HWND hwndModeToolbar;
	HWND hwndEditOptions;
	HWND hwndActionsToolbar;
	HWND hwndEditMode;
	HWND hwndSelectGeom;

	// Properties windows
	HWND hwndGeomProperties;

	HWND hwndMovingCheckbox;
	HWND hwndFuncX, hwndFuncY;
	HWND hwndIntX, hwndIntY;
	HWND hwndAmpX, hwndAmpY;
	HWND hwndBaseX, hwndBaseY;
	HWND hwndCropLX, hwndCropLY;
	HWND hwndCropUX, hwndCropUY;
	HWND hwndCycleX, hwndCycleY;

	// Current editor mode
	EditMode editMode;

	// Current selection mode
	SelMode selMode;

	// Mouse position at start of drag operation
	int dragStartX, dragStartY;

	// Mouse position in previous frame of drag operation
	int dragPrevX, dragPrevY;

	// Currently panning with RMB
	bool panning;

	// X and Y grid square size
	int gridSizeX, gridSizeY;

	// Snap to grid enabled
	bool useGrid;

	// Calculate snap-to-grid co-ordinates
	D2D1_POINT_2L snapToGrid(int x, int y);

	// Scroll the view so the player start position is centred
	void CentreOnPlayer(void);

	// Edge distance of window client area at which to auto-scroll
	int edgeScrollW, edgeScrollH;

	// Amount to auto-scroll at window edge
	int edgeScrollX, edgeScrollY;

	// Geometry type to create next
	SurfaceType createGeomType;

	// Bounding box of geometry being created when creating rectangular geometry
	D2D1_RECT_L createBox;

	// Platform geometry currently being created
	Platform createPlatform;

	// Name of file being edited
	WCHAR editFilename[1000];

	// Load/save level
	void LoadDialog();
	void SaveDialog();
	bool Load(std::string filename, std::string& error);
	bool Save(std::string filename, std::string& error);

	// File changed since last save flag
	bool fileChanged;

	// Show filename/change status in window title
	void UpdateWindowTitle();
	std::string currentTitle;

	// Replace an image with one loaded from a file; keeps the old image if loading fails
	bool ReplaceImage(ImageSDL& image, const TCHAR* filename);

	// Windows helper functions
	WindowsHelper windows;
	TCHAR* WindowName;
	HWND WindowHandle;
	HINSTANCE WindowInstance;

	HWND GetWindow(void);
	void SetWindowTitle(const char* title);
	void SetWindowName(const TCHAR* name);
public:
	void InitializeOnce(void);
};
