// SDL includes
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
// my own header files
#include "header/defines.h"
#include "header/spider.h"
// c header files
#include <math.h>
#include <stdint.h>
// c++ includes
// #include <memory>
#include <cmath>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

// declaring window and stuff
SDL_Window *window;
SDL_Renderer *renderer;
TTF_TextEngine *textEngine;
MIX_Mixer *mixer;
MIX_Track *BGtrack;
bool running = false;
color bgColor = (color){0, 0, 0, 255};

bool sdl_init(const char *name, int w, int h) {
  // inits video
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) has returned false "
                 "| error from SDL : %s",
                 SDL_GetError());
    return false;
  }
  // inits a window
  window = SDL_CreateWindow(name, w, h, 0);
  if (!window || window == nullptr) {
    SDL_LogError(
        SDL_LOG_CATEGORY_ERROR,
        "SDL_CreateWindow has returned false or NULL | error from SDL : %s",
        SDL_GetError());
    SDL_Quit();
    return false;
  }
  // inits a renderer
  renderer = SDL_CreateRenderer(window, NULL);
  if (!renderer || renderer == nullptr) {
    SDL_LogError(
        SDL_LOG_CATEGORY_ERROR,
        "SDL_CreateRenderer has returned false or NULL | error from SDL : %s",
        SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  // set vsync to true so your gpu doesn't explode
  if (!SDL_SetRenderVSync(renderer, 1)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "SDL_SetRenderVSync(renderer, 1) has returned false | error "
                 "from SDL : %s",
                 SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  // inits TTF and a text engine
  if (!TTF_Init()) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "TTF_Init() has returned false | error from SDL : %s",
                 SDL_GetError());
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  textEngine = TTF_CreateRendererTextEngine(renderer);
  if (!MIX_Init()) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "MIX_Init has returned false | error from SDL : %s",
                 SDL_GetError());
    TTF_DestroyRendererTextEngine(textEngine);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
  if (!mixer) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "MIX_CreateMixerDevice() has returned false or null | error "
                 "from SDL : %s",
                 SDL_GetError());
    MIX_Quit();
    TTF_DestroyRendererTextEngine(textEngine);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  BGtrack = MIX_CreateTrack(mixer);
  if (!BGtrack) {
    SDL_LogError(
        SDL_LOG_CATEGORY_ERROR,
        "MIX_CreateTrack() has returned false or null | error from SDL : %s",
        SDL_GetError());
    MIX_Quit();
    TTF_DestroyRendererTextEngine(textEngine);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  running = true;
  SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
  SDL_RenderClear(renderer);
  SDL_RenderPresent(renderer);
  // returns true to show success
  return true;
}

void toggleResizableWindow(void) {
  // sets the window to resizable depending on what the window is right now
  bool isResizable = (SDL_GetWindowFlags(window) & SDL_WINDOW_RESIZABLE) != 0;
  SDL_SetWindowResizable(window, !isResizable);
  // if it sets to resizable reset it
  if (isResizable) {
    SDL_SetWindowSize(window, wW, wH);
  }
}

void sdl_exit() {
  // unloads everything
  MIX_Quit();
  TTF_DestroyRendererTextEngine(textEngine);
  TTF_Quit();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void setBackgroundColor(color c) { bgColor = c; }

void drawRectangle(int x, int y, int w, int h, color c) {
  SDL_FRect rec = {(float)x, (float)y, (float)w,
                   (float)h}; // translates x,y,w,h to SDL_FRect
  SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b,
                         c.a);        // changes renderer color
  SDL_RenderFillRect(renderer, &rec); // fills the rectangle
}

void drawRectangleRec(rectangle rec, color c) {
  // drawRectangle but it uses my own struct
  SDL_FRect frec = {rec.x, rec.y, rec.w, rec.h};
  SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
  SDL_RenderFillRect(renderer, &frec);
}

void drawCircle(circle circ, color c) {
  // does some witchcraft i don't know about
  const int segments = 48;
  SDL_Vertex vertices[segments + 1];
  int indices[segments * 3];

  SDL_FColor fcol = {c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f};

  vertices[0] = (SDL_Vertex){{circ.cx, circ.cy}, fcol, {0.0f, 0.0f}};

  for (int i = 0; i < segments; i++) {
    float angle = (2.0f * (float)M_PI * i) / segments;
    vertices[i + 1] = (SDL_Vertex){{circ.cx + cosf(angle) * circ.radius,
                                    circ.cy + sinf(angle) * circ.radius},
                                   fcol,
                                   {0.0f, 0.0f}};

    indices[i * 3 + 0] = 0;
    indices[i * 3 + 1] = i + 1;
    indices[i * 3 + 2] = (i + 1 == segments) ? 1 : (i + 2);
  }
  SDL_RenderGeometry(renderer, NULL, vertices, segments + 1, indices,
                     segments * 3);
}

void drawText(font f, const std::string &str, float x, float y, color c) {
  // if no font then it returns
  if (!f)
    return;
  // creates "text object" to render
  TTF_Text *textObj = TTF_CreateText(textEngine, f, str.c_str(), 0);
  if (!textObj)
    return;
  // sets renderer color
  TTF_SetTextColor(textObj, c.r, c.g, c.b, c.a);
  TTF_DrawRendererText(textObj, x, y);
  // destroys text so it doesn't memory leak
  TTF_DestroyText(textObj);
}

void drawTextCentered(font f, const std::string &str, float centerX, float y,
                      color c) {
  // does drawText but centered
  if (!f)
    return;
  TTF_Text *textObj = TTF_CreateText(textEngine, f, str.c_str(), 0);
  if (!textObj)
    return;

  int textW = 0, textH = 0;
  TTF_GetTextSize(textObj, &textW, &textH);

  TTF_SetTextColor(textObj, c.r, c.g, c.b, c.a);
  TTF_DrawRendererText(textObj, floorf(centerX - textW / 2.0f), floorf(y));
  TTF_DestroyText(textObj);
}

float mouseX = 0;
float mouseY = 0;

bool mousePressed[6] = {false};

// use MOUSE_BUTTON defines
bool isMouseButtonPressed(int index) {
  return (index < 6) ? mousePressed[index] : false;
}
bool isMouseButtonDown(int button) {
  SDL_MouseButtonFlags state = SDL_GetMouseState(nullptr, nullptr);
  return (state & SDL_BUTTON_MASK(button)) != 0;
}

std::vector<float> getMousePosition() {
  std::vector<float> mousePos;
  mousePos.push_back(mouseX);
  mousePos.push_back(mouseY);
  return mousePos;
}

float getMouseX() { return mouseX; }
float getMouseY() { return mouseY; }

bool isKeyDown(SDL_Scancode key) {
  if (key < 0 || key >= SDL_SCANCODE_COUNT)
    return false;
  const bool *state = SDL_GetKeyboardState(NULL);
  return state[key];
}

bool keysPressed[SDL_SCANCODE_COUNT] = {false};

bool isKeyPressed(SDL_Scancode key) {
  // bro getting isKeyPressed in SDL3 is so weird
  if (key < 0 || key >= SDL_SCANCODE_COUNT)
    return false; // checks if key is out of bounds
  return keysPressed[key];
}

font openFont(const std::string &path, float size) {
  // opens font with c_str() cuz sdl written in c
  font f = TTF_OpenFont(path.c_str(), size);
  if (!f) {
    SDL_LogError(
        SDL_LOG_CATEGORY_ERROR,
        "TTF_OpenFont(%s,%.3f) has returned false | error from SDL : %s",
        path.c_str(), size, SDL_GetError());
    return nullptr;
  }
  return f;
}

void cleanFont(font f) {
  if (f) {
    TTF_CloseFont(f);
  }
}

texture openTexture(const std::string &path) {
  texture tex = IMG_LoadTexture(renderer, path.c_str());
  if (!tex) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "IMG_LoadTexture(renderer, %s) has returned false | error "
                 "from SDL : %s",
                 path.c_str(), SDL_GetError());
    return nullptr;
  }
  SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST); // good for pixel art
  return tex;
}

void cleanTexture(texture tex) {
  if (tex) {
    SDL_DestroyTexture(tex);
  }
}

void drawTexture(texture tex, int x, int y) {
  if (!tex) {
    return;
  }
  SDL_FRect rec = {(float)x, (float)y, (float)tex->w, (float)tex->h};
  SDL_RenderTexture(renderer, tex, NULL, &rec);
}

audio openAudio(const std::string &path) {
  audio a = nullptr;
  a = MIX_LoadAudio(mixer, path.c_str(), false);
  if (a == nullptr || !a) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "MIX_LoadAudio(mixer, %s, true) has returned false or null | "
                 "error from SDL : %s",
                 path.c_str(), SDL_GetError());
  }
  return a;
}

void playAudio(audio a) {
  if (!a) {
    return;
  }
  MIX_PlayAudio(mixer, a);
}

void playBGAudio(audio a) {
  if (!a)
    return;
  MIX_SetTrackAudio(BGtrack, a);
  SDL_PropertiesID props = SDL_CreateProperties();
  SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
  MIX_PlayTrack(BGtrack, props);
  SDL_DestroyProperties(props);
}

// has to be overlapping no contact
bool isCollidingRecs(rectangle a, rectangle b) {
  bool returnValue = false;
  if (a.x < b.x + b.w && a.x + a.w > b.x) {
    if (a.y < b.y + b.h && a.y + a.h > b.y) {
      returnValue = true;
    }
  }
  return returnValue;
}

// gets the angle between two points in degrees
float pointsToAngle(point a, point b) {
  return std::atan2(b.y - a.y, b.x - a.x) * RADTODEG;
}

// uses degrees
void drawRectangleAngle(rectangle rec, float angleDeg, color c) {
  float rad = angleDeg * (3.14159265f / 180.0f);
  float cosA = std::cos(rad);
  float sinA = std::sin(rad);

  float cx = rec.x + rec.w * 0.5f;
  float cy = rec.y + rec.h * 0.5f;

  float hw = rec.w * 0.5f;
  float hh = rec.h * 0.5f;

  float lx[4] = {-hw, hw, hw, -hw};
  float ly[4] = {-hh, -hh, hh, hh};

  SDL_FColor fcol = {c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f};
  SDL_Vertex vertices[4];

  for (int i = 0; i < 4; i++) {
    vertices[i].position.x = cx + (lx[i] * cosA - ly[i] * sinA);
    vertices[i].position.y = cy + (lx[i] * sinA + ly[i] * cosA);
    vertices[i].color = fcol;
    vertices[i].tex_coord = {0.0f, 0.0f};
  }

  int indices[6] = {0, 1, 2, 2, 3, 0};
  SDL_RenderGeometry(renderer, nullptr, vertices, 4, indices, 6);
}

// uses degrees
void drawTextureAngle(texture tex, point p, float angleDeg) {
  if (!tex) {
    return;
  }
  SDL_FRect frec = {p.x, p.y, (float)tex->w, (float)tex->h};
  SDL_RenderTextureRotated(renderer, tex, nullptr, &frec, angleDeg, nullptr,
                           SDL_FLIP_NONE);
}

void quit(void) { running = false; }

float dt = 0.0f;

int main(void) {
  bool success = sdl_init(wT, wW, wH);
  if (!success) {
    std::cout << "sdl_init() has returned false\nexiting program\n";
    return 1;
  }

  init();

  Uint64 lastTime = SDL_GetTicksNS();

  while (running) {
    Uint64 now = SDL_GetTicksNS();
    dt = (float)(now - lastTime) /
         1000000000.0f; // its in nanoseconds so divide by 10^9
    lastTime = now;

    if (dt > 0.05f)
      dt = 0.05f;

    memset(keysPressed, 0, sizeof(keysPressed)); // sets memory of everything in
                                                 // keysPressed to 0 to reset
    memset(mousePressed, 0, sizeof(mousePressed));

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        keysPressed[event.key.scancode] = true;
      } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button < 6) {
          mousePressed[event.button.button] = true;
        }
      } else if (event.type == SDL_EVENT_MOUSE_MOTION) {
        mouseX = event.motion.x;
        mouseY = event.motion.y;
      }
    }
    update(dt);
    SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b,
                           bgColor.a); // BeginDrawing() in raylib
    SDL_RenderClear(renderer);
    draw(dt);
    SDL_RenderPresent(renderer); // EndDrawing() in raylib
  }
  cleanup(); // the user has to clean up after himself
  sdl_exit();
  return 0;
}
