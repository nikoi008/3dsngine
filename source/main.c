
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
    INIT_2D,
    INIT_3D,
    INIT_2D_3D
} initType;

typedef struct{
    initType initScreen0;
    initType initScreen1;

}GlobalContext;

void init(initType typeBottom, initType typeTop){

    switch(typeBottom){
        case INIT_NONE:
            break;
        case INIT_CONSOLE_DEFAULT:
            consoleInit(GFX_BOTTOM, NULL);
            break;
        case INIT_2D:
            C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
            C2D_Prepare();
            break;
        case INIT_3D:
            C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
            break;
        case INIT_2D_3D:
            C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
            C2D_Prepare();
            C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
            break;
    }
    switch(typeTop){
        case INIT_NONE:
            break;
        case INIT_CONSOLE_DEFAULT:
            consoleInit(GFX_TOP, NULL);
            break;
        case INIT_2D:
            C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
            C2D_Prepare();
            break;
        case INIT_3D:
            C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
            break;
        case INIT_2D_3D:
            C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
            C2D_Prepare();
            C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
            break;
    }
    romfsInit();

}


int main(int argc, char **argv)
{

    gfxInitDefault();
    
    
    init(INIT_CONSOLE_DEFAULT,INIT_NONE);
    printf("\x1b[1;1HPress Start to exit.");
    printf("\x1b[2;1HCirclePad position:");
    
    
    while (aptMainLoop())
    {
        
        beginFrame();


        consoleClear();

        if(isKeyHeld(KEY_A)){
            printTextConsole("key a pressed",2,2,-1);
        }
        printTextConsole("TEST",3,2,-1);


        endFrame();
    }
 
    
    gfxExit();
    return 0;
}

