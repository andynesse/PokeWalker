#include "sprite_manager.h"

#include <LittleFS.h>

bool SpriteManager::init() {
    
    return LittleFS.begin();
}

bool SpriteManager::loadSlot(
    uint8_t slot,
    Sprite& sprite)
{
    char path[32];

    snprintf(
        path,
        sizeof(path),
        "/sprites/slot%u.bin",
        slot
    );

    File file = LittleFS.open(path, "r");

    if (!file) {
        return false;
    }

    if (file.size() != sizeof(spriteBuffer)) {
        file.close();
        return false;
    }

    file.read(spriteBuffer, sizeof(spriteBuffer));
    file.close();

    sprite.data = spriteBuffer;
    sprite.width = 48;
    sprite.height = 48;

    return true;
}