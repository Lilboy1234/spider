#pragma once
#include "defines.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdint.h>
#include <string>
#include <vector>

// color struct with rgba
typedef struct color {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
} color;

// rectangle struct
typedef struct rectangle {
  float x;
  float y;
  float w;
  float h;
} rectangle;

// circle struct
// cx,cy = center x, center y
typedef struct circle {
  float cx;
  float cy;
  float radius;
} circle;

typedef struct point {
  float x;
  float y;
} point;

typedef TTF_Font *font;
typedef SDL_Texture *texture;
typedef MIX_Audio *audio;

// window stuff
void toggleResizableWindow(void); // toggles if the window is resizable or not
void setBackgroundColor(
    color c); // sets the background color to the color you gave it

// shapes
void drawRectangle(int x, int y, int w, int h,
                   color c); // draws a rectangle btw x,y point to top left
void drawRectangleRec(rectangle rec,
                      color c); // drawRectangle() but with my own struct
void drawRectangleAngle(rectangle rec, float angleDeg, color c);
void drawCircle(circle circ, color c); // draws a circle with the circle struct

// text stuff
void drawText(
    font f, const std::string &str, float x, float y,
    color c); // draws your text with the font, position, and color you gave it
void drawTextCentered(font font, const std::string &str, float centerX, float y,
                      color c); // drawText() but it automatically centers
font openFont(const std::string &path, float size); // opens a font
void cleanFont(font f); // put this in cleanup() with every font you opened

// texture stuff
texture openTexture(const std::string &path); // opens a texture
void cleanTexture(texture tex); // put this in cleanup() with every texture
void drawTexture(texture tex, int x,
                 int y); // draws a texture with that x and y
void drawTextureAngle(texture tex, point p,
                      float angleDeg); // drawTexture() but you can change angle

// audio stuff
audio openAudio(const std::string &path); // opens an audio
void playAudio(audio a);                  // plays an audio best for sfx
void playBGAudio(audio a); // plays an audio but loops and on a special track
                           // good for bg music

// input stuff
bool isKeyDown(SDL_Scancode key);    // checks if key is down
bool isKeyPressed(SDL_Scancode key); // checks if key just got pressed

// mouse input stuff
std::vector<float> getMousePosition();
float getMouseX();
float getMouseY();
bool isMouseButtonDown(int button);
bool isMouseButtonPressed(int index);

// rectangle stuff
bool isCollidingRecs(rectangle a, rectangle b);

// misc stuff
void quit(); // ends the program

void init(void);
void update(float dt);
void draw(float dt);
void cleanup();
