#ifndef INPUT_H
#define INPUT_H
#include <3ds.h>

bool isKeyDown(u8 key);

bool isKeyHeld(u8 key);
bool isKeyReleased(u8 key);

char* keyToString(u8 key);

#endif // INPUT_H