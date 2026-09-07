#include "sprite_manager.h"

#include <LittleFS.h>

bool SpriteManager::init() {
    
    return LittleFS.begin();
}

bool SpriteManager::loadSlot(
    FileSlot slot,
    Sprite& sprite)
{
    for (int i = 0; i < 6; ++i) {
        if (spriteCache[i].slot == slot) {
            sprite.slot = spriteCache[i].slot;
            sprite.data = spriteCache[i].data;
            sprite.width = spriteCache[i].width;
            sprite.height = spriteCache[i].height;
            return true;
        }
    }

    char path[32];
    if (slot == FileSlot::ACTIVE)
    {
        snprintf(path, sizeof(path), "/pokemon/sprites/active.bin");
    }
    else
    {
        snprintf(path, sizeof(path), "/pokemon/sprites/slot%u.bin", static_cast<unsigned int>(slot));
    }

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

    sprite.slot = slot;
    sprite.data = spriteBuffer;
    sprite.width = 48;
    sprite.height = 48;
    
    SpriteCacheEntry newSpriteCacheEntry;
    newSpriteCacheEntry.slot = slot;
    newSpriteCacheEntry.width = 48;
    newSpriteCacheEntry.height = 48;

    memcpy(
        newSpriteCacheEntry.data,
        spriteBuffer,
        sizeof(spriteBuffer)
    );

    

    if (cacheTail < 5) {
        spriteCache[++cacheTail] = newSpriteCacheEntry;

    } else {
        for (int i = 0; i < 5; ++i) {
            spriteCache[i] = spriteCache[i + 1];
        }
        spriteCache[5] = newSpriteCacheEntry;
    }

    return true;
}