
#include <3ds.h>
#include <stdio.h>

void beginFrame(){
    hidScanInput(); // scans for key presses
}

void endFrame(){
    gfxFlushBuffers();
    gfxSwapBuffers();
 
        //Wait for VBlank
    gspWaitForVBlank();
}
bool isKeyDown(u8 key){
    return hidKeysDown() & key;
}

bool isKeyHeld(u8 key){
    return hidKeysHeld() & key;
}
bool isKeyReleased(u8 key){
    return hidKeysUp() & key;
}

char* keyToString(u8 key){
    char keysNames[32][32] = {
        "KEY_A", "KEY_B", "KEY_SELECT", "KEY_START",
        "KEY_DRIGHT", "KEY_DLEFT", "KEY_DUP", "KEY_DDOWN",
        "KEY_R", "KEY_L", "KEY_X", "KEY_Y",
        "", "", "KEY_ZL", "KEY_ZR",
        "", "", "", "",
        "KEY_TOUCH", "", "", "",
        "KEY_CSTICK_RIGHT", "KEY_CSTICK_LEFT", "KEY_CSTICK_UP", "KEY_CSTICK_DOWN",
        "KEY_CPAD_RIGHT", "KEY_CPAD_LEFT", "KEY_CPAD_UP", "KEY_CPAD_DOWN"
    };

    return keysNames[key];
}

#include <string.h>
#include <stdlib.h>
void printTextConsole(char* string , int row, int column, int color){

    char position[16];
    snprintf(position,sizeof(position),"\x1b[%d;%dH",row,column); 
    char* newString = malloc(sizeof(char) * strlen(string) + 16);
    snprintf(newString,sizeof(char) * strlen(string) + 16,"%s%s",position,string );
    printf("%s",newString);
    free(newString);
}
int main(int argc, char **argv)
{
    //Matrix containing the name of each key. Useful for printing when a key is pressed

 
    // Initialize services
    gfxInitDefault();
    
    //Initialize console on top screen. Using NULL as the second argument tells the console library to use the internal console structure as current one
    consoleInit(GFX_TOP, NULL);
 
    u32 kDownOld = 0, kHeldOld = 0, kUpOld = 0; //In these variables there will be information about keys detected in the previous frame
 
    printf("\x1b[1;1HPress Start to exit.");
    printf("\x1b[2;1HCirclePad position:");
 
    // Main loop
    while (aptMainLoop())
    {
        
        beginFrame();


        consoleClear();

        //These two lines must be rewritten because we cleared the whole console
       // printf("\x1b[1;1HPress Start to exit.");
       // printf("\x1b[2;1HCirclePad position:");

        //printf("\x1b[4;1H %d",hidKeysDown()); //Move the cursor to the fourth row because on the third one we'll write the circle pad position

        if(isKeyHeld(KEY_A)){
            printTextConsole("key a pressed",2,2,-1);
        }
         printTextConsole("TEST",3,2,-1);
        circlePosition pos;
 
        //Read the CirclePad position
        hidCircleRead(&pos);
 
        //Print the CirclePad position
        //printf("\x1b[3;1H%04d; %04d", pos.dx, pos.dy);
 
        endFrame();
    }
 
    // Exit services
    gfxExit();
    return 0;
}

