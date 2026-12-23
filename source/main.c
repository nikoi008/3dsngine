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


int main(int argc, char **argv)
{

    bool t = false;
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
//		C2D_TargetClear(top, C2D_Color32f(0.0f, 0.0f, 0.0f, 1.0f));
//		C2D_SceneBegin(top);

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