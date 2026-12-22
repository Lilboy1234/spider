# sdl-template
my little personal template for sdl3

# how it works and stuff
there is these init(), update(), and draw() functions
that you write in to do stuff if you want global variables for all 3
define it outside of init()

# functions

void toggleResizableWindow(void) 
it's kinda self explanatory

void setBackgroundColor(color c)
it's kinda self explanatory

void drawRectangle(int x, int y, int w, int h, color c)
draws a rectangle (btw x and y are top left corner not center)

void drawRectangleRec(rectangle rec, color c);
draws a rectangle but with my own struct this time

void drawCircle(circle circ, color c)
draws a circle with my own struct (circle struct : cx, cy, radius)
uses centerX and centerY

void drawText(TTF_Font* font, std::string& str, float x, float y, color c)
draws the text of str with the TTF_Font (use openFont() function)

void drawTextCentered(TTF_Font* font, std::string& str, float centerX, float y, color c)
drawText() but x is centered automatically

bool isKeyDown(SDL_Scancode key)
returns if that key is down or not

bool isKeyPressed(SDL_Scancode key)
isKeyDown() but it only returns true if the key just got pressed

TTF_Font* openFont(std::string& path, float size)
opens that font for drawText/drawTextCentered()
example in C++:
TTF_Font* font = openFont("src/fonts/font.ttf", 20);
color c = {100,100,100,255};
drawText(font, "hi", 100, 100, c);
