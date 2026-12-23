#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdint.h>
#include <string>
#include "defines.h"

typedef struct color {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
} color;

typedef struct rectangle {
  float x;
  float y;
  float w;
  float h;
} rectangle;

typedef struct circle {
  float cx;
  float cy;
  float radius;
} circle;

void toggleResizableWindow(void);
void setBackgroundColor(color c);
void drawRectangle(int x, int y, int w, int h, color c);
void drawRectangleRec(rectangle rec, color c);
void drawCircle(circle circ, color c);
void drawText(TTF_Font* font, const std::string& str, float x, float y, color c);
void drawTextCentered(TTF_Font* font, const std::string& str, float centerX, float y, color c);
bool isKeyDown(SDL_Scancode key);
bool isKeyPressed(SDL_Scancode key);
TTF_Font* openFont(const std::string& path, float size);
void quit();

void init(void);
void update(float dt);
void draw(float dt);

