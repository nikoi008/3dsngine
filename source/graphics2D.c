
#include <3ds.h>
#include <citro2d.h>
#include <stdlib.h>
#include "graphics2D.h"




/* TODO MOVE THIS OUT OF HERE */



GlobalContext global3dsContext;

void init(initType typeTop, initType typeBottom){

    bool initialized2D = false;

    global3dsContext.initScreen0 = typeTop;
    global3dsContext.initScreen1 = typeBottom;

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
            global3dsContext.screenRenderTargets[1] = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
            initialized2D = true;
            break;
    }
    switch(typeTop){
        case INIT_NONE:
            break;
        case INIT_CONSOLE_DEFAULT:
            consoleInit(GFX_TOP, NULL);
            break;

        case INIT_2D_3D:
            if(!initialized2D){
                C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
                C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
                C2D_Prepare();
            }
            global3dsContext.screenRenderTargets[0] = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
            break;
    }
    romfsInit();

}


/*TODO MOVE THIS OUT OF HERE */


// todo add to 3ds context
Poke pokes[MAX_SCREENS][MAX_POKES] = {0};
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
    C2D_ImageTint tint;
    u32 white = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    C2D_AlphaImageTint(&sprite.tint, 1.0f);
    C2D_SpriteFromSheet(&sprite.s, sheet, 0);
    C2D_SpriteSetPos(&sprite.s, 0.0f, 0.0f);

    return sprite;
}


void unloadSprite(Sprite *sprite){
    //free(sprite->s);
}
void drawSprite(Sprite *sprite, int screen, float x, float y, float rotation)
{

    if (screen != 0 && screen != 1)
    {
        svcBreak(0);
    }


    if (pokeCounts[screen] >= MAX_POKES)
    {
        svcBreak(0);
    }

    

    Poke* poke = &pokes[screen][pokeCounts[screen]];
    poke->type = POKE_SPRITE_DRAW2D;
    poke->screenToDrawOn = (Screen)screen;
    poke->data.DrawPoke.sprite = sprite->s;
    poke->data.DrawPoke.tint = sprite->tint;
    C2D_SpriteSetPos(&poke->data.DrawPoke.sprite, x, y);
    C2D_SpriteSetRotationDegrees(&poke->data.DrawPoke.sprite, rotation);
    pokeCounts[screen]++;
}

void tintSprite(Sprite* sprite, Colour tint, float strength){
    C2D_PlainImageTint(&sprite->tint,C2D_Color32(tint.r,tint.g,tint.b,tint.a),strength);
}
void drawSpriteEx(Sprite* sprite, int screen, Vector2 position, float rotation);
void resolvePokes()
{

    for (int screen = 0; screen < MAX_SCREENS; screen++)
    {
        if( screen == 0 && global3dsContext.initScreen0 != INIT_2D_3D) continue; //no point to waste time looking through nothing
        if( screen == 1 && global3dsContext.initScreen1 != INIT_2D_3D) continue; 
        C2D_TargetClear(global3dsContext.screenRenderTargets[screen], C2D_Color32f(0.0f, 0.0f, 0.0f, 1.0f));
		C2D_SceneBegin(global3dsContext.screenRenderTargets[screen]);
        for (int i = 0; i < pokeCounts[screen]; i++)
        {
            Poke currentPoke = pokes[screen][i];

            switch (currentPoke.type)
            {
            case POKE_SPRITE_DRAW2D:
                C2D_DrawSpriteTinted(&currentPoke.data.DrawPoke.sprite,&currentPoke.data.DrawPoke.tint);


                break;
            }
        }
        pokeCounts[screen] = 0;
    }
}


AnimatedSprite loadAnimatedSprite(char* name, int frames){
    AnimatedSprite animatedSprite;
    animatedSprite.sheet = C2D_SpriteSheetLoad(name);
    animatedSprite.frames = frames;
    C2D_AlphaImageTint(&animatedSprite.tint, 1.0f);
    return animatedSprite;
}



void tintAnimatedSprite(AnimatedSprite* sprite, Colour tint, float strength){
    C2D_PlainImageTint(&sprite->tint,C2D_Color32(tint.r,tint.g,tint.b,tint.a),strength);
}

void drawAnimatedSprite(AnimatedSprite *animatedSprite, int screen, int frame, float x, float y, float rotation){
    if (screen != 0 && screen != 1)
    {
        svcBreak(0);
    }


    if (pokeCounts[screen] >= MAX_POKES)
    {
        svcBreak(0);
    }

    C2D_Sprite s;
    C2D_SpriteFromSheet(&s,animatedSprite->sheet,frame);
    
    Poke* poke = &pokes[screen][pokeCounts[screen]];
    poke->type = POKE_SPRITE_DRAW2D;
    poke->screenToDrawOn = (Screen)screen;
    poke->data.DrawPoke.sprite = s;
    C2D_SpriteSetPos(&poke->data.DrawPoke.sprite, x, y);
    C2D_SpriteSetRotationDegrees(&poke->data.DrawPoke.sprite, rotation);

    poke->data.DrawPoke.tint = animatedSprite->tint;
    pokeCounts[screen]++;
}