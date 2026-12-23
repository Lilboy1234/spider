#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "defines.h"
#include "engine.h"
#include <stdint.h>
#include <math.h>
#include <string>
#include <iostream>

typedef struct color{
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
}color;

typedef struct rectangle{
  float x;
  float y;
  float w;
  float h;
}rectangle;

typedef struct circle{
  float cx;
  float cy;
  float radius;
}circle;

SDL_Window *window;
SDL_Renderer *renderer;
TTF_TextEngine* textEngine;
bool running = false;

color bgColor = (color){0,0,0,255};

bool sdl_init(const char *name, int w, int h) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL_Init(SDL_INIT_VIDEO) has returned false | error from SDL : %s", SDL_GetError());
    return false;
  }
  window = SDL_CreateWindow(name,w,h,0);
  if (!window || window == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL_CreateWindow has returned false or NULL | error from SDL : %s", SDL_GetError());
    SDL_Quit();
    return false;
  }
  renderer = SDL_CreateRenderer(window, NULL);
  if (!renderer || renderer == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL_CreateRenderer has returned false or NULL | error from SDL : %s", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  if (!SDL_SetRenderVSync(renderer, 1)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_SetRenderVSync(renderer, 1) has returned false | error from SDL : %s", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  } 
  TTF_Init();
  textEngine = TTF_CreateRendererTextEngine(renderer);
  //TTF_Font* font = TTF_OpenFont("assets/font.ttf", 32.0f);
  running = true;
  return true;
}

void toggleResizableWindow(void) {
  bool isResizable = (SDL_GetWindowFlags(window) & SDL_WINDOW_RESIZABLE) != 0;
  SDL_SetWindowResizable(window, !isResizable);
  if (isResizable) {
    SDL_SetWindowSize(window, wW, wH);
  }
}

void sdl_exit() {
  TTF_DestroyRendererTextEngine(textEngine);
  TTF_Quit();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void setBackgroundColor(color c) {
  bgColor = c;
}

void drawRectangle(int x, int y, int w, int h, color c) {
  SDL_FRect rec = {(float)x,(float)y,(float)w,(float)h};
  SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
  SDL_RenderFillRect(renderer, &rec);
}

void drawRectangleRec(rectangle rec, color c) {
  SDL_FRect frec = {rec.x, rec.y, rec.w, rec.h};
  SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
  SDL_RenderFillRect(renderer, &frec);
}

void drawCircle(circle circ, color c) {
    const int segments = 48;
    SDL_Vertex vertices[segments+1];
    int indices[segments * 3];

    SDL_FColor fcol = { c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f };

    vertices[0] = (SDL_Vertex){ { circ.cx, circ.cy }, fcol, { 0.0f, 0.0f } };

    for (int i = 0; i < segments; i++) {
        float angle = (2.0f * (float)M_PI * i) / segments;
        vertices[i + 1] = (SDL_Vertex){
            { circ.cx + cosf(angle) * circ.radius, circ.cy + sinf(angle) * circ.radius },
            fcol,
            { 0.0f, 0.0f }
        };

        indices[i * 3 + 0] = 0;
        indices[i * 3 + 1] = i + 1;
        indices[i * 3 + 2] = (i + 1 == segments) ? 1 : (i + 2);
    }
    SDL_RenderGeometry(renderer, NULL, vertices, segments + 1, indices, segments * 3);
}

void drawText(TTF_Font* font, const std::string& str, float x, float y, color c) {
  if (!font) return;
  TTF_Text* textObj = TTF_CreateText(textEngine, font, str.c_str(), 0);
  if (!textObj) return;
  TTF_SetTextColor(textObj, c.r, c.g, c.b, c.a);
  TTF_DrawRendererText(textObj, x, y);
  TTF_DestroyText(textObj); 
}

void drawTextCentered(TTF_Font* font, const std::string& str, float centerX, float y, color c) {
  if (!font) return;
  TTF_Text* textObj = TTF_CreateText(textEngine, font, str.c_str(), 0);
  if (!textObj) return;

  int textW = 0, textH = 0;
  TTF_GetTextSize(textObj, &textW, &textH);

  TTF_SetTextColor(textObj, c.r, c.g, c.b, c.a);
  TTF_DrawRendererText(textObj, floorf(centerX - textW / 2.0f), floorf(y));
  TTF_DestroyText(textObj);
}

bool isKeyDown(SDL_Scancode key) {
    const bool *state = SDL_GetKeyboardState(NULL);
    return state[key];
}

bool keysPressed[SDL_SCANCODE_COUNT] = {false};

bool isKeyPressed(SDL_Scancode key) {
  // bro getting isKeyPressed in SDL3 is so weird
  return keysPressed[key];
}

TTF_Font* openFont(const std::string& path, float size) {
  TTF_Font* font = TTF_OpenFont(path.c_str(),size);
  if (!font) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "TTF_OpenFont has returned false | error from SDL : %s", SDL_GetError());
    return NULL;
  }
  return font;
}

/*                  */
/* actual code here */
/*     vvv          */

void init() {
}

void update(float dt) {
}

void draw(float dt) {
}

/*        ^^^       */
/* actual code here */
/*                  */

float dt = 0.0f;

int main(void) {
  bool success = sdl_init(wT, wW, wH);
  if (!success) { return 1; }
  init();

  Uint64 lastTime = SDL_GetTicksNS();

  while (running) {
    Uint64 now = SDL_GetTicksNS();
    dt = (float)(now - lastTime) / 1000000000.0f;
    lastTime = now;

    if (dt > 0.05f) dt = 0.05f;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
      if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        keysPressed[event.key.scancode] = true;
      }   
    }
    update(dt);
    SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
    SDL_RenderClear(renderer);
    draw(dt);
    SDL_RenderPresent(renderer);
  }
  sdl_exit();
  return 0;
}

