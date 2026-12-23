#include <3ds.h>
#include <stdio.h>
#include "input.h"
#include "console.h"
#include <citro2d.h>
#include <citro3d.h>
void beginFrame(){
    hidScanInput(); // scans for key presses
}

void endFrame(){
    gfxFlushBuffers();
    gfxSwapBuffers();
 
        //Wait for VBlank
    gspWaitForVBlank();
}


typedef enum {
    INIT_NONE,
    INIT_CONSOLE_DEFAULT,
    INIT_2D_3D
} initType;

typedef struct{
    initType initScreen0;
    initType initScreen1;
    C3D_RenderTarget screenRenderTargets;
}GlobalContext;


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
            
            break;
    }
    switch(typeTop){
        case INIT_NONE:
            break;
        case INIT_CONSOLE_DEFAULT:
            consoleInit(GFX_TOP, NULL);
            break;

        case INIT_2D_3D:
            C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
            C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
            C2D_Prepare();
            
            break;
    }
    romfsInit();

}
typedef struct{
    C2D_Sprite s;
}Sprite;

Sprite loadSprite(int screen, char* name){
    //a bit slower to do
    C2D_SpriteSheet sheet = C2D_SpriteSheetLoad("romfs:/gfx/buildsprites.t3x");

    if (!sheet)
    {
        svcBreak(USERBREAK_PANIC);
    }

    Sprite sprite;
    C2D_SpriteFromSheet(&sprite.s, sheet, 0);
    C2D_SpriteSetPos(&sprite.s, 0.0f, 0.0f);

    return sprite;
}

void drawSprite(Sprite sprite, float x, float y, float rotation){
    C2D_SpriteSetPos(&sprite.s,x,y);
    C2D_DrawSprite(&sprite.s);
}
int main(int argc, char **argv)
{

    gfxInitDefault();
   
    init(INIT_CONSOLE_DEFAULT,INIT_2D_3D);
    printf("\x1b[1;1HPress Start to exit.");
    printf("\x1b[2;1HCirclePad position:");
    
    C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    Sprite s = loadSprite(0,"romfs:/gfx/player.t3x");
    
    while (aptMainLoop())
    {
        
        beginFrame();
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		C2D_TargetClear(top, C2D_Color32f(1.0f, 0.0f, 0.0f, 1.0f));
		C2D_SceneBegin(top);

        consoleClear();

        if(isKeyHeld(KEY_A)){
            printTextConsole("key a pressed",2,2,-1);
        }
        printTextConsole("TEST",3,2,-1);
        drawSprite(s,100,100,0);
    
        C3D_FrameEnd(0);
        gfxFlushBuffers();

    }
 
    romfsExit();
    gfxExit();
    return 0;
}