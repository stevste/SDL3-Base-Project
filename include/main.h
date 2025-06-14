#pragma once

#include <iostream>
#include <stdio.h>
#include <SDL3/SDL.h>

#include "img.h"
#include "Anim.h"

#define STANDARD_TILE_SIZE 16

#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 728

bool initSDL();
void close();