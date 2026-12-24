# spider
sdl3 made easy

# how it works and stuff
there is these init(), update(), draw(), cleanup() functions
that you write in to do stuff
if you want global variables for all 4
define it outside of init()

# init()
put stuff that you want to run only once at startup

# update()
put stuff that needs updating every frame

# draw()
only put draw functions here not update/init

# cleanup()
put stuff that you want to run at end of program
when you do openTexture() or openFont() put cleanTexture() or cleanFont() with the argument of your texture/font

# functions and defines

#define WHITE {255,255,255,255}
#define BLACK {0,0,0,255}

#define RED {255,0,0,255}
#define GREEN {0,255,0,255}
#define BLUE {0,0,255,255}
#define YELLOW {255,255,0,255}
#define PURPLE {255,0,255,255}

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

typedef TTF_Font* font;
typedef SDL_Texture* texture;
typedef MIX_Audio* audio;

void toggleResizableWindow(void); // toggles if the window is resizable or not
void setBackgroundColor(color c); // sets the background color to the color you gave it

void drawRectangle(int x, int y, int w, int h, color c); // draws a rectangle btw x,y point to top left
void drawRectangleRec(rectangle rec, color c); // drawRectangle() but with my own struct

void drawCircle(circle circ, color c); // draws a circle with the circle struct

void drawText(font f, const std::string& str, float x, float y, color c); // draws your text with the font, position, and color you gave it
void drawTextCentered(font font, const std::string& str, float centerX, float y, color c); // drawText() but it automatically centers
font openFont(const std::string& path, float size);
// opens a font example:
//
// font roboto;
//
// init () {
//   roboto = openFont("src/fonts/roboto.ttf", 20);
// }
//
// draw () {
//  drawText(roboto, "hi", 100, 100, {255,255,255,255});
// }

void cleanFont(font f); // put this in cleanup() with every font you opened

texture openTexture(const std::string& path); // opens a texture look at the font example and copy it with texture
void cleanTexture(texture tex); // put this in cleanup() with every texture
void drawTexture(texture tex, int x, int y); // draws a texture with that x and y

audio openAudio(const std::string& path); // opens an audio
void playAudio(audio a); // plays an audio best for sfx
void playBGAudio(audio a); // plays an audio but loops and on a special track good for bg music

bool isKeyDown(SDL_Scancode key); // checks if key is down
bool isKeyPressed(SDL_Scancode key); // checks if key just got pressed

void quit(); // ends the program


