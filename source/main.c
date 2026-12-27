#include <3ds.h>
#include <stdio.h>
#include "input.h"
#include "console.h"
#include <citro2d.h>
#include <citro3d.h>
#include "graphics2D.h"
void beginFrame(){
    hidScanInput(); // scans for key presses
}

void endFrame(){
    gfxFlushBuffers();
    gfxSwapBuffers();
 
        //Wait for VBlank
    gspWaitForVBlank();
}


int main(int argc, char **argv)
{

    bool t = false;
    gfxInitDefault();
   
    init(INIT_2D_3D,INIT_CONSOLE_DEFAULT);
    printf("\x1b[1;1HPress Start to exit.");
    printf("\x1b[2;1HCirclePad position:");
    
    
    Sprite s = loadSprite(0,"romfs:/gfx/buildsprites.t3x");
    AnimatedSprite aSprite = loadAnimatedSprite("romfs:/gfx/player.t3x",10);
    while (aptMainLoop())
    {
        static int x = 0;
        beginFrame();
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

        consoleClear();

        if(isKeyHeld(KEY_A)){
            printTextConsole("key a pressed",2,2,-1);
        }
        printTextConsole("TEST",3,2,-1);
        drawSprite(&s,0,100,100,x++);
        for(int i = 0; i < 10; i++){
            drawAnimatedSprite(&aSprite,0,i,(40* i),100,0);
        }
        printf("%d",C2D_SpriteSheetCount(aSprite.sheet));
        resolvePokes();
        C3D_FrameEnd(0);
        gfxFlushBuffers();

    }
 
    romfsExit();
    gfxExit();
    return 0;
} 