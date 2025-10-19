#pragma once
#include "SDL_Defs.h"

SDL_Surface* LoadImageFile(const char* filename, int* out_w = nullptr, int* out_h = nullptr, int* out_c = nullptr);