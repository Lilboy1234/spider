#include "header/defines.h"
#include "header/spider.h"
#define amount 2

texture cat;
audio catAudio;

float x[amount] = {10.0f};
float speed = 2000.0f;

bool left[amount] = {false};

float deg = 0.0f;

void init(void) {
  for (int i = 0; i < amount; i++) {
    x[i] += 150.0f * i;
  }
  cat = openTexture("src/images/cat.png");
  catAudio = openAudio("src/audio/cat.mp3");
  playBGAudio(catAudio);
}
void update(float dt) {
  deg += 10 * dt;
  if (isKeyPressed(SDL_SCANCODE_Q)) {
    quit();
  }
  for (int i = 0; i < amount; i++) {
    if (isMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      left[i] = true;
    } else if (isMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
      left[i] = false;
    }
    if (x[i] < 10) {
      left[i] = false;
    } else if (x[i] > (wW - 10) - cat->w) {
      left[i] = true;
    }
    x[i] += (left[i] ? -speed : speed) * dt;
  }
}
void draw(float dt) {
  for (int i = 0; i < amount; i++) {
    point p = {x[i], (wH / 2.0f) - (cat->h / 2.0f)};
    drawTextureAngle(cat, p, deg);
  }
}
void cleanup() { cleanTexture(cat); }
