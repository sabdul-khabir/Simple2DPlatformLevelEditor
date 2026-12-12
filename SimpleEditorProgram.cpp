// Simple 2D platform game level editor
// Written by Katy Coe
// (c) Katy Coe 2013
// No unauthorized copying or re-distribution.
// www.djkaty.com

#include "SimpleEditorProgram.h"
#include "resource.h"
#include "SharedPlatformCode.h"
#include <algorithm>
#include "SimpleLevelFile.h"
#include "SimpleAnimation.h"

void SimpleEditorProgram::Init(HWND hWnd, HINSTANCE hInst)
{
	hwndGeomProperties = nullptr; // checked by SelectGeometry() during InitializeOnce()
	InitializeOnce();
	WindowHandle = hWnd;
	WindowInstance = hInst;

	// Resolution must be valid before SetupResources() positions child windows
	RECT rcClient;
	GetClientRect(hWnd, &rcClient);
	ResolutionX = rcClient.right - rcClient.left;
	ResolutionY = rcClient.bottom - rcClient.top;

	SetupResources();

	CalculateSafeDrawArea();//renderer init
	PositionPropertiesWindow();

	memset(draw_str_buf, 0, 1024);
	memset(mouse_geo_info_buf, 0, 1024);
	memset(mouse_geo_info_buf2, 0, 1024);
	memset(mode_change_info_buf, 0, 1024);
	memset(debug_info_buf, 0, 1024);
	draw_debug_text = true;

	DebugLoop(0);

	Invalidate();
}

void SimpleEditorProgram::Close(void)
{
	SimpleRenderSDL::Close();
}
// Initialize
void SimpleEditorProgram::InitializeOnce(void)
{
	// Initialize shared resources
	sharedTools = SharedTools();

	// Load graphics
	// Tiles repeat in both directions; ladders repeat vertically only
	surfaces[(int)SurfaceType::Normal].tile = MakeBrush(MakeImage(L"tile.bmp"), D2D1_EXTEND_MODE_WRAP, D2D1_EXTEND_MODE_WRAP);
	surfaces[(int)SurfaceType::Frictionless].tile = MakeBrush(MakeImage(L"ice-tile.bmp"), D2D1_EXTEND_MODE_WRAP, D2D1_EXTEND_MODE_WRAP);
	surfaces[(int)SurfaceType::Sticky].tile = MakeBrush(MakeImage(L"glue-tile.bmp"), D2D1_EXTEND_MODE_WRAP, D2D1_EXTEND_MODE_WRAP);
	surfaces[(int)SurfaceType::Ladder].tile = MakeBrush(MakeImage(L"ladder.bmp"), D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_WRAP);
	surfaces[(int)SurfaceType::JumpThrough].tile = MakeBrush(MakeImage(L"thru-tile.bmp"), D2D1_EXTEND_MODE_WRAP, D2D1_EXTEND_MODE_WRAP);

	player = MakeImage(L"stickman.bmp");

	// Set default background filenames
	wcscpy_s(backgroundFilename, L"bg.bmp");
	wcscpy_s(mediumgroundFilename, L"mg.bmp");

	background = MakeImage(backgroundFilename);
	mediumground = MakeImage(mediumgroundFilename);

	// Set editing constraints
	for (int i = 0; i < SurfaceTypes; i++)
	{
		constraints[i].Reset();
		constraints[i].allowRotate = true;
		constraints[i].allowScale = true;
		constraints[i].allowSkew = true;
		constraints[i].maxX = 100000;
		constraints[i].maxY = 80;
		constraints[i].stepX = 80;
		constraints[i].stepY = 80;
		constraints[i].scaleX = 0.25f;
		constraints[i].scaleY = 0.25f;
		constraints[i].allowChangeFrom = constraints[i].allowChangeTo = true;
	}

	// Set surface names
	wcscpy_s(constraints[(int)SurfaceType::Normal].name, L"Normal");
	wcscpy_s(constraints[(int)SurfaceType::Frictionless].name, L"Frictionless");
	wcscpy_s(constraints[(int)SurfaceType::Sticky].name, L"Sticky");
	wcscpy_s(constraints[(int)SurfaceType::Ladder].name, L"Ladder");
	wcscpy_s(constraints[(int)SurfaceType::JumpThrough].name, L"Pass-through");

	// Set special constraints
	constraints[(int)SurfaceType::Ladder].allowRotate = false;
	constraints[(int)SurfaceType::Ladder].allowScale = false;
	constraints[(int)SurfaceType::Ladder].allowSkew = false;
	constraints[(int)SurfaceType::Ladder].maxX = 20;
	constraints[(int)SurfaceType::Ladder].maxY = 100000;
	constraints[(int)SurfaceType::Ladder].stepX = 20;
	constraints[(int)SurfaceType::Ladder].stepY = 20;
	constraints[(int)SurfaceType::Ladder].scaleX = 1.f;
	constraints[(int)SurfaceType::Ladder].scaleY = 1.f;
	constraints[(int)SurfaceType::Ladder].allowChangeFrom = constraints[(int)SurfaceType::Ladder].allowChangeTo = false;

	// Set default player position and width/height
	playerStartX = 0;
	playerStartY = 0;

	playerW = 20;
	playerH = 40;

	// No selected items
	selectedPlayer = false;
	selectedGeom = nullptr;
	worldObjects.clear();
	SelectGeometry(worldObjects.end());

	// Start at world origin
	scrollX = 0;
	scrollY = 0;

	// Start modes
	editMode = EM_NewGeom;
	selMode = SM_Move;

	// No drag in progress
	dragStartX = dragStartY = dragPrevX = dragPrevY = -1;

	// No pan in progress
	panning = false;

	// Grid size
	gridSizeX = 20;
	gridSizeY = 20;
	useGrid = false;

	// Auto-scroll settings
	edgeScrollW = 20;
	edgeScrollH = 15;
	edgeScrollX = 20;
	edgeScrollY = 20;

	// Create normal geometry next
	createGeomType = SurfaceType::Normal;

	// Not currently creating geometry
	createBox.left = -1;

	// Not editing any particular file
	wcscpy_s(editFilename, L"untitled.splevel");

	// File not changed yet
	fileChanged = false;
}

// Create level editing interface for Windows
bool SimpleEditorProgram::SetupResources()
{
	// Create empty rebar control
	hwndMainRebar = windows.CreateRebarControl(GetWindow());

	// Create actions toolbar
	int actionButtonIds[] = { AT_New, AT_Load, AT_Save };
	hwndActionsToolbar = windows.CreateToolbar(hwndMainRebar, 3, actionButtonIds, 0, -1, IDS_ActionsToolbar, IDB_ActionsToolbar, 24, 24);

	// Add toolbar band
	windows.AddRebarBand(hwndMainRebar, hwndActionsToolbar, 96);

	// Create mode toolbar
	int modeButtonIds[] = { EM_NewGeom, EM_NewObject, EM_Select };
	hwndModeToolbar = windows.CreateToolbar(hwndMainRebar, 3, modeButtonIds, BTNS_CHECKGROUP, EM_NewGeom, IDS_ModeToolbar, IDB_ModeToolbar, 24, 24);

	// Add toolbar band
	windows.AddRebarBand(hwndMainRebar, hwndModeToolbar, 96);

	// Create edit options toolbar
	int editOptionsButtonIds[] = { EO_Grid };
	hwndEditOptions = windows.CreateToolbar(hwndMainRebar, 1, editOptionsButtonIds, BTNS_CHECK, -1, IDS_EditOptionsToolbar, IDB_EditOptions, 24, 24);

	// Add toolbar band
	windows.AddRebarBand(hwndMainRebar, hwndEditOptions);

	// Create edit mode toolbar
	int editModeButtonIds[] = { SM_Move, SM_Scale, SM_Rotate, SM_Skew };
	hwndEditMode = windows.CreateToolbar(hwndMainRebar, 4, editModeButtonIds, BTNS_CHECKGROUP, SM_Move, IDS_EditModeToolbar, IDB_EditMode, 24, 24);

	// Add toolbar band
	windows.AddRebarBand(hwndMainRebar, hwndEditMode, 130);

	// Create geometry selection drop-down box
	DWORD dwBtnSize = SendMessage(hwndModeToolbar, TB_GETBUTTONSIZE, 0, 0);
	int height = HIWORD(dwBtnSize);

	TCHAR* GeomTypes[SurfaceTypes];
	for (int i = 0; i < SurfaceTypes; i++)
	{
		GeomTypes[i] = new TCHAR[20];
		wcscpy_s(GeomTypes[i], 20, constraints[i].name);
	}

	hwndSelectGeom = windows.
		CreateDropdownList(hwndMainRebar, SurfaceTypes, (const TCHAR**) & GeomTypes[0], 0);

	windows.AddRebarBand(hwndMainRebar, hwndSelectGeom, 150, 24);

	for (int i = 0; i < SurfaceTypes; i++)
		delete[] GeomTypes[i];

	// Display rebar
	ShowWindow(hwndMainRebar, SW_SHOWNORMAL);

	// Create geometry properties sub-window
	windows.CreateWindowClass(L"SimplePlatformerProperties", CS_NOCLOSE);

	hwndGeomProperties = CreateWindowEx(0, L"SimplePlatformerProperties", TEXT(""),
		WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
		ResolutionX - 140, 0, 140, ResolutionY, GetWindow(), nullptr, HINST_THISCOMPONENT, this);

	hwndMovingCheckbox = windows.CreateCheckBox(hwndGeomProperties, L"Enable movement", 5, 50, 130, 20);

	int mW = 60, mL = 5, mR = 75, mTop = 80;

	windows.CreateLabel(hwndGeomProperties, mL, mTop, mW, 20, L"Left/right");
	windows.CreateLabel(hwndGeomProperties, mR, mTop, mW, 20, L"Up/down");

	const TCHAR* animfuncnames[] = { L"Linear", L"Cosine", L"Sine" };

	hwndFuncX = windows.CreateDropdownList(hwndGeomProperties, 3, animfuncnames, 0, mL, mTop + 20, mW, 24);
	hwndFuncY = windows.CreateDropdownList(hwndGeomProperties, 3, animfuncnames, 0, mR, mTop + 20, mW, 24);

	windows.CreateLabel(hwndGeomProperties, mL, mTop + 50, mW * 2, 20, L"Animation time (ms)");

	hwndIntX = windows.CreateTextBox(hwndGeomProperties, mL, mTop + 70, mW, 20);
	hwndIntY = windows.CreateTextBox(hwndGeomProperties, mR, mTop + 70, mW, 20);

	windows.CreateLabel(hwndGeomProperties, mL, mTop + 100, mW * 2, 20, L"Movement (pixels)");

	hwndAmpX = windows.CreateTextBox(hwndGeomProperties, mL, mTop + 120, mW, 20);
	hwndAmpY = windows.CreateTextBox(hwndGeomProperties, mR, mTop + 120, mW, 20);

	windows.CreateLabel(hwndGeomProperties, mL, mTop + 150, mW * 2, 20, L"Origin offset");

	hwndBaseX = windows.CreateTextBox(hwndGeomProperties, mL, mTop + 170, mW, 20);
	hwndBaseY = windows.CreateTextBox(hwndGeomProperties, mR, mTop + 170, mW, 20);

	windows.CreateLabel(hwndGeomProperties, mL, mTop + 200, mW * 2, 20, L"Cropping factors");

	hwndCropLX = windows.CreateTextBox(hwndGeomProperties, mL, mTop + 220, mW, 20);
	hwndCropLY = windows.CreateTextBox(hwndGeomProperties, mR, mTop + 220, mW, 20);
	hwndCropUX = windows.CreateTextBox(hwndGeomProperties, mL, mTop + 245, mW, 20);
	hwndCropUY = windows.CreateTextBox(hwndGeomProperties, mR, mTop + 245, mW, 20);

	windows.CreateLabel(hwndGeomProperties, mL, mTop + 275, mW * 2, 20, L"Animation loop type");

	const TCHAR* animcyclenames[] = { L"Repeat", L"Reverse" };

	hwndCycleX = windows.CreateDropdownList(hwndGeomProperties, 2, animcyclenames, 0, mL, mTop + 295, mW, 24);
	hwndCycleY = windows.CreateDropdownList(hwndGeomProperties, 2, animcyclenames, 0, mR, mTop + 295, mW, 24);

	return true;
}

// Keep the geometry properties window docked to the right edge, below the toolbar
void SimpleEditorProgram::PositionPropertiesWindow(void)
{
	if (!hwndGeomProperties) return;

	const int panelWidth = 140;
	const int top = safeClientRect.top;
	const int height = std::max(0, ResolutionY - top);

	SetWindowPos(hwndGeomProperties, HWND_TOP, ResolutionX - panelWidth, top, panelWidth, height, SWP_NOACTIVATE);
}

// Process size
bool SimpleEditorProgram::OnWindowResize(unsigned int width, unsigned int height, bool finished_resize)
{
	char buf[512];
	sprintf_s(buf, 512, "SimpleEditorProgram::OnWindowResize() w:%i h:%i finished?%i", width, height, finished_resize);
	OutputDebugStringA(buf);

	TRACE("OnWindowResize(width:%i height:%i finished:%i", width, height, finished_resize);
	if (!finished_resize) return false;


	this->ResolutionX = width;
	this->ResolutionY = height;

	olc::utils::geom2d::rect<float> rc;
	rc.pos.x = rc.pos.y = 0;
	rc.size.x = width;
	rc.size.y = height;

	Viewport = SimpleGeometry(rc);

	CalculateSafeDrawArea();
	SimpleRenderSDL::ResizeScreen(width, height, WindowHandle);
	PositionPropertiesWindow();

	Invalidate();

	return true;
}

// Process mouse clicks
bool SimpleEditorProgram::OnMouseButton(UINT message, int mouseX, int mouseY, WPARAM flags)
{
	//account for toolbar
	mouseY -= safeClientRect.top;

	// Change mouse co-ordinates to current world co-ordinates
	const int worldX = mouseX + scrollX;
	const int worldY = mouseY + scrollY;

	// Start any left-button drag regardless of edit mode
	if (message == WM_LBUTTONDOWN || message == WM_MBUTTONDOWN)
	{
		if (dragStartX == -1)
		{
			dragStartX = mouseX;
			dragStartY = mouseY;
		}

		dragPrevX = mouseX;
		dragPrevY = mouseY;
	}

	// Stop dragging regardless of edit mode
	if (message == WM_LBUTTONUP || message == WM_MBUTTONUP)
	{
		dragStartX = dragStartY = dragPrevX = dragPrevY = -1;

		// File changed
		fileChanged = true;

		if (editMode == EM_Select)
		{
			// Snap geometry to grid if needed at end of transform operation
			if (selectedGeom)
			{
				D2D1_RECT_F b = selectedGeom->geom.GetBounds();
				D2D1_POINT_2L g = snapToGrid(static_cast<int>(b.left), static_cast<int>(b.top));

				selectedGeom->def.topLeftX += g.x - static_cast<int>(b.left);
				selectedGeom->def.topLeftY += g.y - static_cast<int>(b.top);

				selectedGeom->geom = sharedTools.CreateGeometry(selectedGeom->def);
				TRACE("UPDATED GEO OF SELECTED ITEM - FINISHED DRAG - TODO: POSITION NOT SET!!");
				sprintf_s(mouse_geo_info_buf, 1024, "WORLD OBJECT UPDATED MX:%i MY:%i WORLDX:%i WORLDY:%i OBJX:%i OBJY:%i TYPE:%s", mouseX, mouseY, worldX, worldY, g.x, g.y, surfaceTypeToString(selectedGeom->def.surface));
			}

			return true;
		}
	}

	// Select geometry or game object at mouse cursor
	if (message == WM_LBUTTONDOWN && editMode == EM_Select)
	{
		// Don't undo selection if we are still in the bounding box of the selected object
		if (selectedGeom)
		{
			TRACE("GEO ALREADY SELECTED - TODO: PROBABLY DOES NOT WORK");
			D2D1_RECT_F b = selectedGeom->geom.GetBounds();
			if (b.left <= worldX && b.right >= worldX && b.top <= worldY && b.bottom >= worldY)
				return true;
		}

		// No selection
		selectedPlayer = false;
		SelectGeometry(worldObjects.end());//Resets selectedGeom

		// See if we have selected the player
		if (worldX >= playerStartX && worldX < playerStartX + playerW && worldY >= playerStartY && worldY < playerStartY + playerH)
		{
			selectedPlayer = true;

			// Change edit mode to move
			selMode = SM_Move;
			windows.SetToolbarItem(hwndEditMode, selMode);
			TRACE("PLAYER SELECTED");
			sprintf_s(mouse_geo_info_buf, 1024, "PLAYER SELECTED MX:%i MY:%i WORLDX:%i WORLDY:%i OBJX:%f OBJY:%f", mouseX, mouseY, worldX, worldY, playerStartX, playerStartY);
			Invalidate();
			return true;
		}

		// See if we have selected geometry
		SelectGeometry(worldObjects.end());

		for (auto it = worldObjects.begin(); it != worldObjects.end(); it++)
		{
			D2D1_RECT_F rect = (*it).geom.GetBounds();

			if (rect.left <= worldX && rect.right >= worldX && rect.top <= worldY && rect.bottom >= worldY)
			{
				if ((*it).geom.ContainsPoint(worldX, worldY))
				{
					TRACE("WORLD OBJECT SELECTED");
					sprintf_s(mouse_geo_info_buf, 1024, "WORLD OBJECT SELECTED MX:%i MY:%i WORLDX:%i WORLDY:%i OBJX:%f OBJY:%f TYPE:%s", mouseX, mouseY, worldX, worldY, rect.left, rect.top, surfaceTypeToString((*it).def.surface));
					SelectGeometry(it);
				}
			}
		}

		// Set surface type in toolbar to same as surface type of selected object
		if (selectedGeom)
		{
			createGeomType = (*selectedGeomIt).def.surface;
			windows.SetDropdownItem(hwndSelectGeom, (int)createGeomType);
		}
		Invalidate();
		return true;
	}

	// Start creating rectangular geometry
	if (message == WM_LBUTTONDOWN && editMode == EM_NewGeom)
	{
		// Create initial bounding box using mouse cursor as top-left point
		D2D1_POINT_2L g = snapToGrid(worldX, worldY);
		createBox.left = g.x;
		createBox.top = g.y;
		createBox.right = g.x + constraints[(int)createGeomType].stepX;
		createBox.bottom = g.y + constraints[(int)createGeomType].stepY;

		// Create default platform definition
		GeometryDefinition& cp = createPlatform.def;
		cp.Reset(); // NOT memset: GeometryDefinition contains std::vector members

		cp.surface = createGeomType;
		cp.topLeftX = g.x;
		cp.topLeftY = g.y;
		cp.width = createBox.right - createBox.left;
		cp.height = createBox.bottom - createBox.top;
		cp.moveCropUpperX = cp.moveCropUpperY = 1.0f;
		cp.moveCycleTypeX = cp.moveCycleTypeY = SimpleAnimation::Repeat;
		cp.moveIntervalX = cp.moveIntervalY = 1000;
		cp.moveFuncX = cp.moveFuncY = MT_Linear;
		cp.rotPoint = cp.skewPoint = cp.scalePoint = PointTopLeft;
		cp.scalePoint = PointTopLeft;
		cp.scaleX = constraints[(int)createGeomType].scaleX;
		cp.scaleY = constraints[(int)createGeomType].scaleY;
		cp.shape = GT_Rectangle;

		createPlatform.geom = sharedTools.CreateGeometry(cp);/// createPlatform.def);
		auto testBoundsResult = createPlatform.geom.GetBounds();//test

		TRACE("CREATING NEW GEO: X:%i (BOUNDSX:%f) Y:%i (BOUNDSY:%f) RIGHT:%i (BOUNDSRIGHT:%f) BOTTOM:%i (BOUNDSBOTTOM:%f)", g.x, testBoundsResult.left, g.y, testBoundsResult.top, (g.x + cp.width), testBoundsResult.right, (createBox.bottom), testBoundsResult.bottom);

		sprintf_s(mouse_geo_info_buf, 1024, "WORLD OBJECT CREATING MX:%i MY:%i WORLDX:%i WORLDY:%i SNAPX:%i SNAPY:%i W:%i H:%i TYPE:%s", mouseX, mouseY, worldX, worldY, g.x, g.y, cp.width, cp.height, surfaceTypeToString(createGeomType));
		TRACE("CREATED NEW PLATFORM GEO - ON MOUSE DOWN %s", mouse_geo_info_buf);
		Invalidate();
		return true;
	}

	// Stop creating geometry
	if (message == WM_LBUTTONUP && editMode == EM_NewGeom && createBox.left != -1)
	{
		// Add new geometry to game world
		worldObjects.push_back(createPlatform);

		// Not currently creating geometry
		createBox.left = -1;

		// File has been changed
		fileChanged = true;

		// Make selection
		SelectGeometry(worldObjects.end() - 1);

		TRACE("STOP CREATING GEOMETRY PLATFORM - NOW IT IS SELECTED");
		sprintf_s(mouse_geo_info_buf, 1024, "WORLD OBJECT CREATED MX:%i MY:%i WORLDX:%i WORLDY:%i SNAPX:%i SNAPY:%i W:%i H:%i TYPE:%s", mouseX, mouseY, worldX, worldY, createPlatform.def.topLeftX, createPlatform.def.topLeftY, createPlatform.def.width, createPlatform.def.height, surfaceTypeToString(createPlatform.def.surface));
		Invalidate();
		return true;
	}

	// Start panning the game world
	if (message == WM_RBUTTONDOWN)
	{
		dragPrevX = mouseX;
		dragPrevY = mouseY;

		panning = true;
		sprintf_s(mouse_geo_info_buf, 1024, "STARTING PANNING scrollX:%i scrollY:%i", scrollX, scrollY);
		TRACE("START PAN");
		Invalidate();
		return true;
	}

	// Stop panning the game world
	if (message == WM_RBUTTONUP)
	{
		dragStartX = dragStartY = dragPrevX = dragPrevY = -1;

		D2D1_POINT_2L p = snapToGrid(scrollX, scrollY);
		scrollX = p.x;
		scrollY = p.y;

		panning = false;
		sprintf_s(mouse_geo_info_buf, 1024, "ENDED PANNING scrollX:%i scrollY:%i", scrollX, scrollY);
		TRACE("END PAN");
		Invalidate();
		return true;
	}

	return false;
}

// Mouse movement/drag
bool SimpleEditorProgram::OnMouseMove(int mouseX, int mouseY, WPARAM flags)
{
	int dX, dY, tdX, tdY;

	//adjust for toolbar
	mouseY -= safeClientRect.top;

	// Auto-scroll when dragging at window edges
	if (dragStartX != -1)
	{
		//if (mouseX >= ResolutionX - edgeScrollW) scrollX -= edgeScrollX;
		//if (mouseX < edgeScrollW) scrollX += edgeScrollX;
		//if (mouseY >= ResolutionY - edgeScrollH) scrollY -= edgeScrollY;
		//if (mouseY < edgeScrollH + 23 /* toolbar height */) scrollY += edgeScrollY;
	}

	// Calculate movement delta from previous frame
	if (dragPrevX != -1 || panning)
	{
		dX = mouseX - dragPrevX;
		dY = mouseY - dragPrevY;
		tdX = mouseX - dragStartX;
		tdY = mouseY - dragStartY;
	}

	const int worldX = mouseX + scrollX;
	const int worldY = mouseY + scrollY;

	sprintf_s(mouse_geo_info_buf, 1024, "MX:%i MY:%i WORLDX:%i WORLDY:%i", mouseX, mouseY, worldX, worldY);

	bool processed = false;
	const bool isLeftMouseDown = (flags & MK_LBUTTON);
	const bool isMiddleMouseDown = (flags & MK_MBUTTON);
	const bool isRightMouseDown = (flags & MK_RBUTTON);

	// Move the player
	if (((isLeftMouseDown && selMode == SM_Move) || isMiddleMouseDown) && editMode == EM_Select && selectedPlayer && dragPrevX != -1)
	{
		D2D1_POINT_2L g = snapToGrid(worldX - playerW / 2, worldY - playerH / 2);

		playerStartX = static_cast<float>(g.x);
		playerStartY = static_cast<float>(g.y);
		sprintf_s(mouse_geo_info_buf, 1024, "PLAYER DRAGGING DX:%i DY:%i TDX:%i TDY:%i  OBJX:%f OBJY:%f", dX, dY, tdX,tdY, playerStartX, playerStartY);
		processed = true;
	}

	// Move a piece of geometry
	if (((isLeftMouseDown && selMode == SM_Move) || isMiddleMouseDown) && editMode == EM_Select && selectedGeom && dragPrevX != -1)
	{
		D2D1_POINT_2L undo = snapToGrid(dragStartX - dragPrevX, dragStartY - dragPrevY);
		D2D1_POINT_2L update = snapToGrid(tdX, tdY);

		// First frame of movement may require snapping the bounds as well
		D2D1_RECT_F b = selectedGeom->geom.GetBounds();
		D2D1_POINT_2L snapBounds = snapToGrid(static_cast<int>(b.left), static_cast<int>(b.top));

		// Update object definition
		selectedGeom->def.topLeftX += -static_cast<int>(b.left) + snapBounds.x + undo.x + update.x;
		selectedGeom->def.topLeftY += -static_cast<int>(b.top) + snapBounds.y + undo.y + update.y;

		// Re-generate geometry
		selectedGeom->geom = sharedTools.CreateGeometry(selectedGeom->def);
		TRACE("UPDATED GEO OF SELECTED ITEM - CURRENTLY DRAGGING");
		sprintf_s(mouse_geo_info_buf, 1024, "WORLDOBJECT DRAGGING DX:%i DY:%i TDX:%i TDY:%i  OBJX:%i OBJY:%i", dX, dY, tdX, tdY, selectedGeom->def.topLeftX, selectedGeom->def.topLeftY);
		processed = true;
	}

	// Scale a piece of geometry
	if (isLeftMouseDown && editMode == EM_Select && selMode == SM_Scale && selectedGeom && dragPrevX != -1)
	{
		if (constraints[(int)selectedGeom->def.surface].allowScale)
		{
			float sfX = (dX < 0 ? 0.97f : 1.03f);
			float sfY = (dY < 0 ? 0.97f : 1.03f);

			if (!dX) { dX = 1; sfX = 1.f; }
			if (!dY) { dY = 1; sfY = 1.f; }

			dX /= abs(dX);
			dY /= abs(dY);

			selectedGeom->def.scaleX *= abs(dX) * sfX;
			selectedGeom->def.scaleY *= abs(dY) * sfY;

			selectedGeom->geom = sharedTools.CreateGeometry(selectedGeom->def);
			TRACE("UPDATED GEO OF SELECTED ITEM - SCALING");
			sprintf_s(mouse_geo_info_buf, 1024, "WORLDOBJECT SCALING DX:%i DY:%i TDX:%i TDY:%i  OBJSCALEX:%f OBJSCALEY:%f", dX, dY, tdX, tdY, selectedGeom->def.scaleX, selectedGeom->def.scaleY);
			processed = true;
		}
	}

	// Rotate a piece of geometry
	if (isLeftMouseDown && editMode == EM_Select && selMode == SM_Rotate && selectedGeom && dragPrevX != -1)
	{
		if (constraints[(int)selectedGeom->def.surface].allowRotate)
		{
			selectedGeom->def.rotAngle += dY;

			selectedGeom->geom = sharedTools.CreateGeometry(selectedGeom->def);
			TRACE("UPDATED GEO OF SELECTED ITEM - ROTATING");
			sprintf_s(mouse_geo_info_buf, 1024, "WORLDOBJECT ROTATING DX:%i DY:%i TDX:%i TDY:%i  OBJROT:%f", dX, dY, tdX, tdY, selectedGeom->def.rotAngle);
			processed = true;
		}
	}

	// Skew a piece of geometry
	if (isLeftMouseDown && editMode == EM_Select && selMode == SM_Skew && selectedGeom && dragPrevX != -1)
	{
		if (constraints[(int)selectedGeom->def.surface].allowSkew)
		{
			selectedGeom->def.skewAngleX -= dX;
			selectedGeom->def.skewAngleY += dY;

			selectedGeom->geom = sharedTools.CreateGeometry(selectedGeom->def);
			sprintf_s(mouse_geo_info_buf, 1024, "WORLDOBJECT SCALING DX:%i DY:%i TDX:%i TDY:%i  OBJSKEWX:%f OBJSKEWY:%f", dX, dY, tdX, tdY, selectedGeom->def.skewAngleX, selectedGeom->def.skewAngleY);
			TRACE("UPDATED GEO OF SELECTED ITEM - SKEWING");
		}

		processed = true;
	}

	// Continue drag operation to create rectangular geometry
	if (isLeftMouseDown && editMode == EM_NewGeom && createBox.left != -1)
	{
		D2D1_POINT_2L g = snapToGrid(worldX, worldY);

		// NOTE: Only the right and bottom values change, the top/left stays where the user clicked
		// 
		// Update width and height. The width and height are not updated unless the distance is greater than the step distance
		if (g.x > createBox.left)
			createBox.right = static_cast<LONG>((g.x - createBox.left) / constraints[(int)createGeomType].scaleX) + createBox.left;

		if (g.y > createBox.top)
			createBox.bottom = static_cast<LONG>((g.y - createBox.top) / constraints[(int)createGeomType].scaleY) + createBox.top;


		// Enforce min and max sizes
		// Clamp width and height to minimum and maximum dimensions
		createBox.right = std::min(std::max(createBox.right - createBox.left, (long)constraints[(int)createGeomType].stepX), (long)constraints[(int)createGeomType].maxX) + createBox.left;
		createBox.bottom = std::min(std::max(createBox.bottom - createBox.top, (long)constraints[(int)createGeomType].stepY), (long)constraints[(int)createGeomType].maxY) + createBox.top;

		// Enforce step size
		// Round width and height to minimum step increment
		createBox.right -= (createBox.right - createBox.left) % constraints[(int)createGeomType].stepX;
		createBox.bottom -= (createBox.bottom - createBox.top) % constraints[(int)createGeomType].stepY;

		// Update geometry definition
		createPlatform.def.width = createBox.right - createBox.left;
		createPlatform.def.height = createBox.bottom - createBox.top;
		createPlatform.geom = sharedTools.CreateGeometry(createPlatform.def);

		sprintf_s(mouse_geo_info_buf, 1024, "WORLD OBJECT CREATING AND SIZING MX:%i MY:%i WX:%i WY:%i SNAPX:%i SNAPY:%i W:%i H:%i TYPE:%s", mouseX, mouseY, worldX, worldY, g.x, g.y, createPlatform.def.width, createPlatform.def.height, surfaceTypeToString(createPlatform.def.surface));
		//sprintf_s(mouse_geo_info_buf2, 1024, "CBLeft:%i CBTop:%i CBRight:%i CBBottom:%i GX:%i GY:%i", createBox.left, createBox.top, createBox.right, createBox.bottom, g.x, g.y);

		TRACE("CREATING GEO OF SELECTED ITEM - DRAGGING");
		processed = true;
	}

	// Pan around game world if dragging with RMB
	if (isRightMouseDown && panning)
	{
		// world = screen + scroll, so moving the scroll against the mouse makes the
		// world follow the cursor
		scrollX -= dX;
		scrollY -= dY;
		sprintf_s(mouse_geo_info_buf, 1024, "PANNING MX:%i MY:%i WORLDX:%i WORLDY:%i DX:%i DY:%i SCROLLX:%i SCROLLY:%i", mouseX, mouseY, worldX, worldY, dX, dY, scrollX, scrollY);
		processed = true;
	}

	// Remember current mouse co-ordinates for next frame
	if (dragPrevX != -1)
	{
		dragPrevX = mouseX;
		dragPrevY = mouseY;
	}

	//if (processed)
	{
		Invalidate();
	}

	return processed;
}

// Key presses
bool SimpleEditorProgram::OnKeyDown(int vKey, unsigned int flags, bool prevKeyState)
{
	// Delete selected geometry
	// NOTE: SelectGeometry() writes the properties window back into the previously
	// selected object, so always de-select BEFORE erasing it from worldObjects,
	// otherwise it writes into freed memory.
	if (vKey == VK_DELETE && selectedGeom)
	{
		auto it = selectedGeomIt;
		SelectGeometry(worldObjects.end());
		worldObjects.erase(it);
		fileChanged = true;
		sprintf_s(mode_change_info_buf, 1024, "DELETED SELECTED ITEM");
		Invalidate();
		return true;
	}

	// Bring selected geometry to front of render queue
	if (vKey == 'F' && selectedGeom)
	{
		auto it = selectedGeomIt;
		SelectGeometry(worldObjects.end()); // flush property edits into *it
		Platform p = *it;
		worldObjects.erase(it);
		worldObjects.push_back(p);
		SelectGeometry(worldObjects.end() - 1);
		fileChanged = true;
		sprintf_s(mode_change_info_buf, 1024, "SELECTED ITEM TO FRONT");
		Invalidate();
		return true;
	}

	// Push selected geometry to back of render queue
	if (vKey == 'B' && selectedGeom)
	{
		auto it = selectedGeomIt;
		SelectGeometry(worldObjects.end()); // flush property edits into *it
		Platform p = *it;
		worldObjects.erase(it);
		worldObjects.push_front(p);
		SelectGeometry(worldObjects.begin());
		fileChanged = true;
		sprintf_s(mode_change_info_buf, 1024, "SELECTED ITEM TO BACK");
		Invalidate();
		return true;
	}

	// Snap geometry to nearest 90 degree angle of rotation, or rotate 90 degrees more
	if (vKey == 'S' && selectedGeom)
	{
		if (static_cast<int>(selectedGeom->def.rotAngle) % 90)
			selectedGeom->def.rotAngle -= static_cast<int>(selectedGeom->def.rotAngle) % 90;
		else
			selectedGeom->def.rotAngle += 90;

		selectedGeom->geom = sharedTools.CreateGeometry(selectedGeom->def);
		sprintf_s(mode_change_info_buf, 1024, "SELECTED ITEM SNAPPED ANGLE");
		TRACE("SNAPPING GEO");
		Invalidate();
		return true;
	}

	// Toggle grid on/off
	if (vKey == 'G')
	{
		useGrid = !useGrid;
		windows.SetToolbarItem(hwndEditOptions, EO_Grid, useGrid);
		Invalidate();
		return true;
	}

	// Center game world view on player
	if (vKey == 'P')
	{
		CentreOnPlayer();
		Invalidate();
		return true;
	}

	if (vKey == 'D')
	{
		draw_debug_text = !draw_debug_text;
		Invalidate();
		return true;
	}

	return false;
}

// Extensions to Windows message pump
bool SimpleEditorProgram::OnWindowsMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	bool processed = false;

	switch (message) {
	case WM_COMMAND:

		// Click in actions toolbar
		if ((HWND)lParam == hwndActionsToolbar)
		{
			processed = true;

			switch ((ActionType)wParam) {

				// New level
			case AT_New:
				if (MessageBox(NULL,
					L"Creating a new level will discard any unsaved changes to the existing level. Continue?",
					L"Confirm Create New Level",
					MB_ICONEXCLAMATION | MB_YESNO) == IDYES)
				{
					// De-select before clearing so no dangling pointer is left behind
					SelectGeometry(worldObjects.end());
					selectedPlayer = false;
					createBox.left = -1;
					worldObjects.clear();
					fileChanged = false;
					wcscpy_s(editFilename, L"untitled.splevel");
					scrollX = scrollY = 0;
					playerStartX = playerStartY = 0;
					Invalidate();
				}
				break;

				// Load level
			case AT_Load:
				LoadDialog();
				Invalidate();
				break;

				// Save level
			case AT_Save:
				SaveDialog();
				break;
			}
		}

		// Click in mode toolbar
		if ((HWND)lParam == hwndModeToolbar && HIWORD(wParam) == BN_CLICKED)
		{
			processed = true;
			editMode = (EditMode)LOWORD(wParam);
		}

		// Click in edit/selection mode toolbar
		if ((HWND)lParam == hwndEditMode && HIWORD(wParam) == BN_CLICKED)
		{
			processed = true;
			selMode = (SelMode)LOWORD(wParam);
		}

		// Surface type drop-down changed
		if ((HWND)lParam == hwndSelectGeom && HIWORD(wParam) == CBN_SELCHANGE)
		{
			processed = true;
			SurfaceType cGT = (SurfaceType)windows.GetDropdownItem((HWND)lParam);
			TRACE("dropdown value SURFACETYPE %s", surfaceTypeToString(cGT));
			// If there is selected geometry, update its surface type if allowed
			if (selectedGeom)
			{
				if (constraints[(int)(*selectedGeomIt).def.surface].allowChangeFrom && constraints[(int)cGT].allowChangeTo)
				{
					TRACE("SURFACE TYPE CHANGE IS ALLOWED - OK");
					if ((*selectedGeomIt).def.surface != cGT)
					{
						(*selectedGeomIt).def.surface = cGT;
						fileChanged = true;
					}
				}
				else
				{
					TRACE("SURFACE TYPE CHANGE IS NOT ALLOWED");
					cGT = createGeomType;
				}
			}
			TRACE("will set value SURFACETYPE %s", surfaceTypeToString(cGT));
			createGeomType = cGT;
			windows.SetDropdownItem((HWND)lParam, (int)createGeomType);

			// Show the new surface straight away
			Invalidate();
		}

		// Click in edit options toolbar
		if ((HWND)lParam == hwndEditOptions)
		{
			processed = true;

			useGrid = windows.IsToolbarItemChecked((HWND)lParam, EO_Grid);

			if (useGrid)
			{
				D2D1_POINT_2L p = snapToGrid(scrollX, scrollY);
				scrollX = p.x;
				scrollY = p.y;
			}

			Invalidate();
		}

		// Give focus back to the parent window or we don't get WM_KEYDOWN events,
		// and redraw so mode/help text changes show immediately
		if (processed)
		{
			SetFocus(GetWindow());
			Invalidate();
		}

		break;
	}

	return processed;
}

bool SimpleEditorProgram::ReplaceImage(ImageSDL& image, const TCHAR* filename)
{
	ImageSDL loaded = MakeImage(filename);
	if (!loaded.hBitmap)
	{
		TRACE("ReplaceImage(%ls) - unable to load, keeping current image", filename);
		return false;
	}

	if (image.hBitmap)
		SDL_FreeSurface(image.hBitmap);

	image = loaded;
	image.name = NULL; // MakeImage stores the caller's pointer, which may not outlive this call
	return true;
}

// Scroll so the player start position is in the middle of the drawing area
void SimpleEditorProgram::CentreOnPlayer(void)
{
	scrollX = static_cast<int>(playerStartX) + playerW / 2 - GetWidth() / 2;
	scrollY = static_cast<int>(playerStartY) + playerH / 2 - GetHeight() / 2;
}

// Snap supplied mouse or world co-ordinates to grid if active
D2D1_POINT_2L SimpleEditorProgram::snapToGrid(int x, int y)
{
	D2D1_POINT_2L p = D2D1::Point2L(x, y);

	if (useGrid)
	{
		p.x = (x / gridSizeX) * gridSizeX;
		p.y = (y / gridSizeY) * gridSizeY;
	}

	return p;
}

extern const char* ConvertToNarrow(const TCHAR* orig);
std::string StringFactory(PWSTR str)
{
	auto narrow = ConvertToNarrow(str);
	std::string res(narrow);

	delete[] narrow;
	return res;
}

std::string StringFactory(int i)
{
	return std::to_string(i);
}

std::string StringFactory(double d)
{
	// Shortest form ("0", "1", "2.5") like the original editor, not "0.000000"
	char buf[64];
	sprintf_s(buf, sizeof(buf), "%.10g", d);
	return buf;
}
// Load the game world
void SimpleEditorProgram::LoadDialog()
{
	PWSTR file;

	COMDLG_FILTERSPEC ft[] = {
		{ L"SimplePlatformer Levels", L"*.ssf" }
	};

	file = windows.LoadDialog(FOS_STRICTFILETYPES | FOS_DONTADDTORECENT, ft, 1, 0, L"ssf");

	if (file)
	{
		// De-select any selection
		SelectGeometry(worldObjects.end());
		selectedPlayer = false;

		// Load the level; on failure the current level is left untouched
		std::string error;
		if (!Load(StringFactory(file), error))
		{
			std::wstring msg = L"Unable to load level:\n" + std::wstring(file) + L"\n\n" + std::wstring(error.begin(), error.end());
			MessageBox(GetWindow(), msg.c_str(), L"Load Level", MB_ICONERROR | MB_OK);
			CoTaskMemFree(file);
			return;
		}

		// Show the level's backgrounds. If a file can't be loaded (e.g. the level
		// names bg.png but only bg.bmp exists) the current image is kept, and the
		// filename from the level is still saved back unchanged.
		ReplaceImage(background, backgroundFilename);
		ReplaceImage(mediumground, mediumgroundFilename);

		// Save the filename of the level
		wcscpy_s(editFilename, file);

		// No changes made yet
		fileChanged = false;

		// Update filename in window title
		UpdateWindowTitle();

		// Set world scroll to centre on player
		CentreOnPlayer();

		// Set mode to selection tool
		editMode = EM_Select;
		windows.SetToolbarItem(hwndModeToolbar, editMode);

		CoTaskMemFree(file);
	}
}

bool SimpleEditorProgram::Load(std::string filename, std::string& error)
{
	LevelFile lf;
	if (!lf.Load(filename.c_str()))
	{
		error = lf.error;
		TRACE("Load(%s) failed: %s", filename.c_str(), error.c_str());
		return false;
	}

	// Player start position in level
	playerStartX = static_cast<float>(lf.playerStartX);
	playerStartY = static_cast<float>(lf.playerStartY);

	// Geometry definitions for each platform
	worldObjects.clear();
	for (const GeometryDefinition& def : lf.defs)
	{
		Platform p;
		p.def = def;
		p.geom = sharedTools.CreateGeometry(p.def);
		worldObjects.push_back(p);
	}

	// Name of background and mediumground
	size_t numConverted;
	mbstowcs_s(&numConverted, backgroundFilename, _countof(backgroundFilename), lf.backgroundFilename.c_str(), _TRUNCATE);
	mbstowcs_s(&numConverted, mediumgroundFilename, _countof(mediumgroundFilename), lf.mediumgroundFilename.c_str(), _TRUNCATE);

	return true;
}

// Save the game world
void SimpleEditorProgram::SaveDialog()
{
	PWSTR file;

	COMDLG_FILTERSPEC ft[] = {
		{ L"SimplePlatformer Levels", L"*.ssf" }
	};

	file = windows.SaveDialog(FOS_STRICTFILETYPES | FOS_DONTADDTORECENT, ft, 1, 0, L"ssf");

	if (file)
	{
		// Persist any changes to currently selected geometry properties
		SelectGeometry(worldObjects.end());

		// Save the level
		std::string error;
		if (!Save(StringFactory(file), error))
		{
			std::wstring msg = L"Unable to save level:\n" + std::wstring(file) + L"\n\n" + std::wstring(error.begin(), error.end());
			MessageBox(GetWindow(), msg.c_str(), L"Save Level", MB_ICONERROR | MB_OK);
			CoTaskMemFree(file);
			return;
		}

		// Store the filename of the level being edited
		wcscpy_s(editFilename, file);

		// No changes made since save
		fileChanged = false;

		// Update filename in window title
		UpdateWindowTitle();

		CoTaskMemFree(file);
	}
}

bool SimpleEditorProgram::Save(std::string filename, std::string& error)
{
	LevelFile lf;

	// Player start position in level
	lf.playerStartX = static_cast<int>(playerStartX);
	lf.playerStartY = static_cast<int>(playerStartY);

	// Geometry definitions for each platform
	for (auto it = worldObjects.begin(); it != worldObjects.end(); it++)
	{
		lf.defs.push_back((*it).def);
	}
	lf.numWorldObjects = static_cast<int>(lf.defs.size());

	// Name of background and mediumground
	lf.backgroundFilename = StringFactory(backgroundFilename);
	lf.mediumgroundFilename = StringFactory(mediumgroundFilename);

	if (!lf.Save(filename.c_str()))
	{
		error = lf.error;
		return false;
	}

	return true;
}

// Select geometry and do properties window processing
void SimpleEditorProgram::SelectGeometry(std::deque<Platform>::iterator selected)
{
	// Remember previously selected geometry
	Platform* previousGeom = selectedGeom;

	// Select new geometry
	selectedGeomIt = selected;

	if (selected != worldObjects.end())
		selectedGeom = &(*selected);
	else
		selectedGeom = nullptr;

	if (hwndGeomProperties)
	{
		// Hide the geometry properties window if there is no selection now
		if (!selectedGeom)
			ShowWindow(hwndGeomProperties, SW_HIDE);

		// If the selection has changed
		if (previousGeom != selectedGeom && previousGeom)
		{
			// Save any edits to the geometry properties of the previously selected geometry
			GeometryDefinition& d = previousGeom->def;

			d.moving = windows.IsChecked(hwndMovingCheckbox);

			d.moveFuncX = (MovementType)(windows.GetDropdownItem(hwndFuncX) + 1);
			d.moveFuncY = (MovementType)(windows.GetDropdownItem(hwndFuncY) + 1);

			d.moveIntervalX = atoi(windows.GetBoxText(hwndIntX).c_str());
			d.moveIntervalY = atoi(windows.GetBoxText(hwndIntY).c_str());

			d.moveAmplitudeX = atof(windows.GetBoxText(hwndAmpX).c_str());
			d.moveAmplitudeY = atof(windows.GetBoxText(hwndAmpY).c_str());

			d.moveBaseX = atof(windows.GetBoxText(hwndBaseX).c_str());
			d.moveBaseY = atof(windows.GetBoxText(hwndBaseY).c_str());

			d.moveCropLowerX = atof(windows.GetBoxText(hwndCropLX).c_str());
			d.moveCropLowerY = atof(windows.GetBoxText(hwndCropLY).c_str());

			d.moveCropUpperX = atof(windows.GetBoxText(hwndCropUX).c_str());
			d.moveCropUpperY = atof(windows.GetBoxText(hwndCropUY).c_str());

			d.moveCycleTypeX = (windows.GetDropdownItem(hwndCycleX) == 0 ? SimpleAnimation::Repeat : SimpleAnimation::Reverse);
			d.moveCycleTypeY = (windows.GetDropdownItem(hwndCycleY) == 0 ? SimpleAnimation::Repeat : SimpleAnimation::Reverse);
		}

		// If there is an active selection
		if (selectedGeom)
		{
			// Set the geometry properties window to show the properties of the selected geometry
			windows.SetChecked(hwndMovingCheckbox, selectedGeom->def.moving);

			windows.SetDropdownItem(hwndFuncX, selectedGeom->def.moveFuncX - 1);
			windows.SetDropdownItem(hwndFuncY, selectedGeom->def.moveFuncY - 1);

			windows.SetBoxText(hwndIntX, StringFactory(selectedGeom->def.moveIntervalX));
			windows.SetBoxText(hwndIntY, StringFactory(selectedGeom->def.moveIntervalY));

			windows.SetBoxText(hwndAmpX, StringFactory(selectedGeom->def.moveAmplitudeX));
			windows.SetBoxText(hwndAmpY, StringFactory(selectedGeom->def.moveAmplitudeY));

			windows.SetBoxText(hwndBaseX, StringFactory(selectedGeom->def.moveBaseX));
			windows.SetBoxText(hwndBaseY, StringFactory(selectedGeom->def.moveBaseY));

			windows.SetBoxText(hwndCropLX, StringFactory(selectedGeom->def.moveCropLowerX));
			windows.SetBoxText(hwndCropLY, StringFactory(selectedGeom->def.moveCropLowerY));

			windows.SetBoxText(hwndCropUX, StringFactory(selectedGeom->def.moveCropUpperX));
			windows.SetBoxText(hwndCropUY, StringFactory(selectedGeom->def.moveCropUpperY));

			windows.SetDropdownItem(hwndCycleX, (selectedGeom->def.moveCycleTypeX == SimpleAnimation::Repeat ? 0 : 1));
			windows.SetDropdownItem(hwndCycleY, (selectedGeom->def.moveCycleTypeY == SimpleAnimation::Repeat ? 0 : 1));

			// Display the geometry properties window
			ShowWindow(hwndGeomProperties, SW_NORMAL);
		}
	}
}

// Update the window title
void SimpleEditorProgram::UpdateWindowTitle()
{
	std::string title = StringFactory(editFilename);
	title = title.substr(title.find_last_of("\\") + 1) + (fileChanged ? "*" : "") + " | " + StringFactory(WindowName);

	// Only touch the window when the title actually changes
	if (title == currentTitle) return;
	currentTitle = title;

	SetWindowTitle(title.c_str());
}

void SimpleEditorProgram::CalculateSafeDrawArea(void)
{
	RECT clientRect;
	GetClientRect(GetWindow(), &clientRect);

	// Assuming hToolbar is the handle to your toolbar control
	RECT toolbarRect;
	GetWindowRect(hwndActionsToolbar, &toolbarRect);
	ScreenToClient(GetWindow(), (LPPOINT)&toolbarRect.left);
	ScreenToClient(GetWindow(), (LPPOINT)&toolbarRect.right);

	// Calculate the drawing region below the toolbar
	RECT bitmapDrawingRect;
	bitmapDrawingRect.left = clientRect.left;
	bitmapDrawingRect.top = toolbarRect.bottom + toolbarRect.top; // Start drawing below the toolbar
	bitmapDrawingRect.right = clientRect.right;
	bitmapDrawingRect.bottom = clientRect.bottom;
	SetSafeClientRect(bitmapDrawingRect, GetWindow());
}
// Render the game world
void SimpleEditorProgram::DrawScene()
{
	if (!IsRendererInit())
	{
		TRACE("Renderer is NOT Initialized!!");
		return;
	}

	// Size of the drawing area (client area below the toolbar)
	const int viewW = GetWidth();
	const int viewH = GetHeight();

	const COLORREF clearRef = GetColourRGB(GetBackgroundColour());
	Clear(GetRValue(clearRef), GetGValue(clearRef), GetBValue(clearRef), 255);

	// Draw the background and 'mediumground' stretched over the view, as in the
	// original editor (they don't scroll; they are only there for context)
	Viewport.SetTransform(glm::mat4(1.0f));
	if (background.hBitmap)
		BltStretched(background.hBitmap, 0, 0, viewW, viewH);
	if (mediumground.hBitmap)
		BltStretched(mediumground.hBitmap, 0, 0, viewW, viewH);

	// Set scroll amount (screen = world - scroll)
	D2D1_POINT_2L scroll = snapToGrid(scrollX, scrollY);
	Viewport.SetTransform(glm::translate(glm::mat4(1.0f), glm::vec3(static_cast<float>(scroll.x), static_cast<float>(scroll.y), 0.0f)));

	// View rectangle in world co-ordinates for culling
	const float viewLeft = static_cast<float>(scroll.x);
	const float viewTop = static_cast<float>(scroll.y);
	const float viewRight = viewLeft + viewW;
	const float viewBottom = viewTop + viewH;

	// Draw the landscape objects
	for (auto it = worldObjects.begin(); it != worldObjects.end(); it++)
	{
		const D2D1_RECT_F bounds = it->geom.GetBounds();

		// Skip objects that are completely off screen
		if (bounds.right < viewLeft || bounds.left > viewRight || bounds.bottom < viewTop || bounds.top > viewBottom)
			continue;

		SetBrush(surfaces[(int)it->def.surface].tile);
		FillGeom(it->geom);

		// Show movement indicators if the geometry can move
		if (it->def.moving)
		{
			GeometryDefinition& d = it->def;

			SetBrush(Colour::LightBlue);
			FillRoundedRectangleWH(static_cast<int>(d.topLeftX + d.moveBaseX - 5), d.topLeftY - 5, 10, 10, 5, 5);
			FillRoundedRectangleWH(d.topLeftX - 5, static_cast<int>(d.topLeftY + d.moveBaseY - 5), 10, 10, 5, 5);

			if (d.moveFuncX == MT_Linear)
				LineWH(static_cast<int>(d.topLeftX + d.moveBaseX), d.topLeftY, static_cast<int>(d.moveAmplitudeX), 1, 3.f);

			else if (d.moveFuncX == MT_Cosine || d.moveFuncX == MT_Sine)
				LineWH(static_cast<int>(d.topLeftX + d.moveBaseX - d.moveAmplitudeX), d.topLeftY, static_cast<int>(d.moveAmplitudeX * 2), 1, 3.f);

			if (d.moveFuncY == MT_Linear)
				LineWH(d.topLeftX, static_cast<int>(d.topLeftY + d.moveBaseY), 1, static_cast<int>(d.moveAmplitudeY), 3.f);

			else if (d.moveFuncY == MT_Cosine || d.moveFuncY == MT_Sine)
				LineWH(d.topLeftX, static_cast<int>(d.topLeftY + d.moveBaseY - d.moveAmplitudeY), 1, static_cast<int>(d.moveAmplitudeY * 2), 3.f);
		}
	}

	// Draw the player
	if (player.hBitmap)
		Blt(player.hBitmap, static_cast<int>(playerStartX), static_cast<int>(playerStartY));

	// Draw the geometry currently being created
	if (createBox.left != -1)
	{
		SetBrush(surfaces[(int)createPlatform.def.surface].tile);
		FillGeom(createPlatform.geom);

		// Draw bounding box
		SetBrush(Colour::Yellow);
		DrawRectangleWH(createPlatform.def.topLeftX, createPlatform.def.topLeftY,
			static_cast<int>(createPlatform.def.width * createPlatform.def.scaleX),
			static_cast<int>(createPlatform.def.height * createPlatform.def.scaleY));
	}

	// Draw bounding box of currently selected item
	SetBrush(Colour::White);

	// (geometry)
	if (selectedGeom)
	{
		D2D1_RECT_F b = selectedGeom->geom.GetBounds();

		DrawRectangle(static_cast<int>(b.left), static_cast<int>(b.top), static_cast<int>(b.right), static_cast<int>(b.bottom));
		DrawRectangle(static_cast<int>(b.left) - 1, static_cast<int>(b.top) - 1, static_cast<int>(b.right) + 1, static_cast<int>(b.bottom) + 1);
	}

	// (player)
	if (selectedPlayer)
	{
		DrawRectangleWH(static_cast<int>(playerStartX), static_cast<int>(playerStartY), playerW, playerH);
		DrawRectangleWH(static_cast<int>(playerStartX - 1), static_cast<int>(playerStartY - 1), playerW + 2, playerH + 2);
	}

	// Everything below is drawn in screen space
	Viewport.SetTransform(glm::mat4(1.0f));

	// Draw the grid if needed, aligned to world co-ordinates
	if (useGrid)
	{
		SetBrush(Colour::SlateGray);

		const int startX = ((-scroll.x) % gridSizeX + gridSizeX) % gridSizeX;
		const int startY = ((-scroll.y) % gridSizeY + gridSizeY) % gridSizeY;

		for (int x = startX; x < viewW; x += gridSizeX)
			LineWH(x, 0, 0, viewH, 0.3f);

		for (int y = startY; y < viewH; y += gridSizeY)
			LineWH(0, y, viewW, 0, 0.3f);
	}

	// Instructions (built-in 8x8 font)
	const int lineH = 16;
	const int charW = 8;
	const int margin = 10;

	// Right edge of the visible drawing area (the properties window covers the right side)
	const bool propsVisible = hwndGeomProperties && IsWindowVisible(hwndGeomProperties);
	const int rightEdge = viewW - (propsVisible ? 140 : 0) - margin;

	if (editMode == EM_Select)
	{
		const char* lines[] = {
			"Press F to bring object to front",
			"Press B to push object to back",
			"Press DELETE to delete object",
			"Drag with left button to distort object",
			"Hold mouse wheel to move selected object",
			"Change surface type drop-down to re-surface object"
		};
		for (int i = 0; i < _countof(lines); i++)
			Text(margin + 15, margin + i * lineH, lines[i], Colour::White, 0, 0);
	}

	if (editMode == EM_NewGeom)
		Text(margin + 15, margin, "Drag with left button to create geometry", Colour::White, 0, 0);

	{
		const char* lines[] = {
			"RMB (hold) - pan view",
			"G - toggle grid",
			"S - snap sel. to nearest plane / rot 90",
			"P - centre on player",
			"D - toggle debug text"
		};
		for (int i = 0; i < _countof(lines); i++)
		{
			const int x = rightEdge - static_cast<int>(strlen(lines[i])) * charW;
			Text(x, margin + i * lineH, lines[i], Colour::White, 0, 0);
		}
	}

	if (draw_debug_text)
	{
		const int y = viewH - 5 * lineH - margin;
		sprintf_s(draw_str_buf, 1024, "WorldObjects: %llu  Scroll: %i,%i", (unsigned long long)worldObjects.size(), scroll.x, scroll.y);
		Text(margin, y, draw_str_buf, Colour::Yellow, 0, 0);
		Text(margin, y + lineH, mouse_geo_info_buf, Colour::Yellow, 0, 0);
		Text(margin, y + lineH * 2, mouse_geo_info_buf2, Colour::Yellow, 0, 0);
		Text(margin, y + lineH * 3, mode_change_info_buf, Colour::Yellow, 0, 0);
		Text(margin, y + lineH * 4, debug_info_buf, Colour::Yellow, 0, 0);
	}

	DebugLoop(2);
}

void SimpleEditorProgram::Invalidate(void)
{
	DrawScene();
	UpdateWindowTitle();
	InvalidateRect(WindowHandle, NULL, FALSE);
	RedrawWindow(WindowHandle, NULL, NULL, RDW_INVALIDATE | RDW_INTERNALPAINT | RDW_UPDATENOW);
}

bool SimpleEditorProgram::OnPaint(HDC hdc)
{
	//Flip slash Copy
	this->Copy(hdc);

	return true;
}

bool SimpleEditorProgram::Notify(LPNMHDR pNMHDR)
{
	switch (pNMHDR->code)
	{
		case TTN_GETDISPINFO:
			LPTOOLTIPTEXT lpttt = (LPTOOLTIPTEXT)pNMHDR;

			// Set the instance of the module that contains the resource.
			lpttt->hinst = WindowInstance;

			UINT_PTR idButton = lpttt->hdr.idFrom;
			TRACE("IDBUTTON: %lu", idButton);
			sprintf_s(debug_info_buf, 1024, "NOTIFY:%lu", idButton);
			switch (idButton)
			{

			}
			Invalidate();
		break;
	}
	return true;
}

HWND SimpleEditorProgram::GetWindow(void)
{
	return this->WindowHandle;
}

void SimpleEditorProgram::SetWindowTitle(const char* title)
{
	//this->WindowName = title;
	::SetWindowTextA(this->WindowHandle, title);
}

void SimpleEditorProgram::SetWindowName(const TCHAR* name)
{
	this->WindowName = (TCHAR*)name;
}
//SimpleGeometry  sg;
GeometryDefinition debugGeoDef;
SimpleGeometry debugSimpleGeoFromDef;
void SimpleEditorProgram::DebugLoop(int state)
{
	return;//disable for now
	if (state == 0)
	{
		//Initialize

				// Create default platform definition
		//GeometryDefinition& cp = debugGeoDef;
		//memset(&cp, 0, sizeof(GeometryDefinition));
		debugGeoDef.Reset();
		debugGeoDef.surface = SurfaceType::Normal;
		debugGeoDef.topLeftX = 100;
		debugGeoDef.topLeftY = 100;
		debugGeoDef.width = 200;
		debugGeoDef.height = 100;
		debugGeoDef.moveCropUpperX = debugGeoDef.moveCropUpperY = 1.0f;
		debugGeoDef.moveCycleTypeX = debugGeoDef.moveCycleTypeY = SimpleAnimation::Repeat;
		debugGeoDef.moveIntervalX = debugGeoDef.moveIntervalY = 1000;
		debugGeoDef.moveFuncX = debugGeoDef.moveFuncY = MT_Linear;
		debugGeoDef.rotPoint = debugGeoDef.skewPoint = debugGeoDef.scalePoint = PointTopLeft;
		debugGeoDef.scalePoint = PointTopLeft;
		debugGeoDef.scaleX = .25f;
		debugGeoDef.scaleY =.25f;
		debugGeoDef.shape = GT_Rectangle;

		debugGeoDef.rotPoint = PointTopRight;

		//debugGeoDef.skewAngleX = .3f;
		debugSimpleGeoFromDef = sharedTools.CreateGeometry(debugGeoDef);/// createPlatform.def);
		//sg.SetDebugGeo(100, 100, 200, 100);
	}
	else if (state == 1)
	{
		//Update
		//GeometryDefinition& cp = debugGeoDef;
		debugGeoDef.rotAngle += 1;
		debugSimpleGeoFromDef = sharedTools.CreateGeometry(debugGeoDef);/// createPlatform.def);
		Invalidate();
	}
	else if (state == 2)
	{
		// Draw bounding box
		SetBrush(Colour::Yellow);
		DrawRectangleWH(debugGeoDef.topLeftX, debugGeoDef.topLeftY,
			static_cast<int>(debugGeoDef.width * debugGeoDef.scaleX),
			static_cast<int>(debugGeoDef.height * debugGeoDef.scaleY));

		//Draw
		auto resPoints = debugSimpleGeoFromDef.UpdatePoints();
		Circle(resPoints[0].x, resPoints[0].y, 10, 255, 255, 255, 255);
		Circle(resPoints[1].x, resPoints[1].y, 10, 0, 255, 255, 255);
		Circle(resPoints[2].x, resPoints[2].y, 10, 255, 0, 255, 255);
		Circle(resPoints[3].x, resPoints[3].y, 10, 255, 255, 0, 255);

		//top
		Line(resPoints[0].x, resPoints[0].y, resPoints[1].x, resPoints[1].y, 0, 0, 255);
		//right
		Line(resPoints[1].x, resPoints[1].y, resPoints[2].x, resPoints[2].y, 0, 0, 255);
		//bottom
		Line(resPoints[2].x, resPoints[2].y, resPoints[3].x, resPoints[3].y, 0, 0, 255);
		//left
		Line(resPoints[3].x, resPoints[3].y, resPoints[0].x, resPoints[0].y, 0, 0, 255);

		TRACE("P0: %f %f", resPoints[0].x, resPoints[0].y);
	}
}
// Application entry point
void Simple2DStart()
{
	SimpleEditorProgram test;
	test.SetWindowName(L"SimplePlatformer Level Editor by Katy Coe");
	test.SetBackgroundColour(Colour::Black);
	test.SetResizableWindow(false);
	//test.Run();
}
