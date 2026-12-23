
#ifndef GRAPHICS2D_H
#define GRAPHICS2D_H

#include <3ds.h>
#include <citro2d.h>

typedef struct
{
    C2D_Sprite s;
} Sprite;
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
            C2D_Sprite *sprite;
            float x, y, rotation;
        } DrawPoke;
    } data;

} Poke;

extern Poke pokes[MAX_SCREENS][MAX_POKES];
extern int pokeCounts;

Sprite loadSprite(int screen, char *name);
void drawSprite(Sprite *sprite, int screen, float x, float y, float rotation);
void resolvePokes(void);

#endif
