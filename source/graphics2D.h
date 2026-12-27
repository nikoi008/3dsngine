
#ifndef GRAPHICS2D_H
#define GRAPHICS2D_H

#include <3ds.h>
#include <citro2d.h>


typedef enum {
    INIT_NONE,
    INIT_CONSOLE_DEFAULT,
    INIT_2D_3D
} initType;

typedef struct{
    initType initScreen0;
    initType initScreen1;
    C3D_RenderTarget* screenRenderTargets[2];
}GlobalContext;

void init(initType typeTop, initType typeBottom);

/* remove the stuff at the top later */
typedef struct
{
    C2D_Sprite s;
} Sprite;


typedef struct
{
    C2D_SpriteSheet sheet;
    int frames;
}AnimatedSprite;



typedef enum
{
    SCREEN_TOP = 0,
    SCREEN_BOTTOM = 1
} Screen;
typedef enum
{
    POKE_SPRITE_DRAW2D
} PokeType;

#define MAX_POKES 1024
#define MAX_SCREENS 2

typedef struct
{
    PokeType type;
    Screen screenToDrawOn;
    union
    {
        struct
        {
            C2D_Sprite sprite;
            float x, y, rotation;
        } DrawPoke;
    } data;

} Poke;

extern Poke pokes[MAX_SCREENS][MAX_POKES];
extern int pokeCounts[MAX_SCREENS];

Sprite loadSprite(int screen, char *name);
void drawSprite(Sprite *sprite, int screen, float x, float y, float rotation);
void resolvePokes(void);

AnimatedSprite loadAnimatedSprite(char* name, int frames);
void drawAnimatedSprite(AnimatedSprite *animatedSprite, int screen, int frame, float x, float y, float rotation);

#endif
