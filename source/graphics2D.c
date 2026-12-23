
#include <3ds.h>
#include <citro2d.h>
#include "graphics2D.h"




/* TODO MOVE THIS OUT OF HERE */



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

GlobalContext global3dsContext;

void init(initType typeBottom, initType typeTop){

    switch(typeBottom){
        case INIT_NONE:
            break;
        case INIT_CONSOLE_DEFAULT:
            consoleInit(GFX_BOTTOM, NULL);
            break;
        case INIT_2D_3D:
            C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
            C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
            C2D_Prepare();
            global3dsContext.screenRenderTargets[0] = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
            
            break;
    }
    switch(typeTop){
        case INIT_NONE:
            break;
        case INIT_CONSOLE_DEFAULT:
            consoleInit(GFX_TOP, NULL);
            break;

        case INIT_2D_3D:
            if(typeBottom != INIT_2D_3D){ //not sure what happens when you initialise twice but im not gonna risk it
                C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
                C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
                C2D_Prepare();
                 global3dsContext.screenRenderTargets[0] = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
            }
            
            break;
    }
    romfsInit();

}


/*TODO MOVE THIS OUT OF HERE */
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

// todo add to 3ds context
Poke pokes[MAX_SCREENS][MAX_POKES];
int pokeCounts[MAX_SCREENS] = {0};



Sprite loadSprite(int screen, char *name)
{
    // a bit slower to do
    C2D_SpriteSheet sheet = C2D_SpriteSheetLoad(name);

    if (!sheet)
    {
        svcBreak(USERBREAK_PANIC);
    }

    Sprite sprite;
    C2D_SpriteFromSheet(&sprite.s, sheet, 0);
    C2D_SpriteSetPos(&sprite.s, 0.0f, 0.0f);

    return sprite;
}

void drawSprite(Sprite *sprite, int screen, float x, float y, float rotation)
{

    if (screen != 0 || screen != 1)
    {
        svcBreak(0);
    }


    if (pokeCounts[screen] + 1 <= MAX_POKES)
    {
        svcBreak(0);
    }

    pokes[screen][pokeCounts[screen]].screenToDrawOn = screen; // THIS MUST ONLY BE 0 OR 1
    pokes[screen][pokeCounts[screen]].type = POKE_SPRITE_DRAW2D;
    pokes[screen][pokeCounts[screen]].data.DrawPoke.sprite = &sprite->s;
    pokes[screen][pokeCounts[screen]].data.DrawPoke.rotation = rotation;
    pokes[screen][pokeCounts[screen]].data.DrawPoke.x = x;
    pokes[screen][pokeCounts[screen]].data.DrawPoke.y = y;

    pokeCounts[screen]++;
}

void resolvePokes()
{

    for (int screen = 0; screen < MAX_SCREENS; screen++)
    {
        if( screen == 0 && global3dsContext.initScreen0 != INIT_2D_3D) continue; //no point to waste time looking through nothing
        if( screen == 1 && global3dsContext.initScreen1 != INIT_2D_3D) continue; 
        C2D_TargetClear(global3dsContext.screenRenderTargets[screen], C2D_Color32f(0.0f, 0.0f, 0.0f, 1.0f));
		C2D_SceneBegin(global3dsContext.screenRenderTargets[screen]);
        for (int i = 0; i < MAX_POKES; i++)
        {
            Poke currentPoke = {};
            currentPoke = pokes[screen][i];
            
            switch (currentPoke.type)
            {
            case POKE_SPRITE_DRAW2D:
                C2D_SpriteSetPos(currentPoke.data.DrawPoke.sprite, currentPoke.data.DrawPoke.x, currentPoke.data.DrawPoke.y);
                C2D_SpriteSetRotationDegrees(currentPoke.data.DrawPoke.sprite, currentPoke.data.DrawPoke.rotation);
                C2D_DrawSprite(currentPoke.data.DrawPoke.sprite);

                break;
            }
        }
    }
}
