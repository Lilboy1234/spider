#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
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

typedef TTF_Font* sdl_font;
typedef SDL_Texture* texture;
typedef MIX_Audio* audio;

void toggleResizableWindow(void);
void setBackgroundColor(color c);

void drawRectangle(int x, int y, int w, int h, color c);
void drawRectangleRec(rectangle rec, color c);

void drawCircle(circle circ, color c);

void drawText(sdl_font font, const std::string& str, float x, float y, color c);
void drawTextCentered(sdl_font font, const std::string& str, float centerX, float y, color c);
sdl_font openFont(const std::string& path, float size);
void cleanFont(sdl_font font);

texture openTexture(const std::string& path);
void cleanTexture(texture tex);
void drawTexture(texture tex, int x, int y);

audio openAudio(const std::string& path);
void playAudio(audio a);
void playBGAudio(audio a);

bool isKeyDown(SDL_Scancode key);
bool isKeyPressed(SDL_Scancode key);

void quit();

void init(void);
void update(float dt);
void draw(float dt);
void cleanup();

