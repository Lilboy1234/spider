#include "header/spider.h"
#include "header/defines.h"

texture cat;
audio catAudio;

float x = 100.0f;
float speed = 600.0f;

bool left = false;

void init(void) {
  cat = openTexture("src/images/cat.jpeg");
  catAudio = openAudio("src/audio/cat.mp3");
  playBGAudio(catAudio);
}
void update(float dt) {
  if (isKeyPressed(SDL_SCANCODE_Q)) {
    quit();
  }
  if (x < 100) {
    left = false;
  }else if (x > (wW-100)-cat->w) {
    left = true;
  }
  x += (left ? -speed:speed)*dt;
}
void draw(float dt) {
  drawTexture(cat, (int)x, 100);
}
void cleanup() {
  cleanTexture(cat);
}
