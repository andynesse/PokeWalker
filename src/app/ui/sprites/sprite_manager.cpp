#include "sprite_manager.h"

#include "esp_littlefs.h"
#include "esp_log.h"
#include "esp_err.h"
#include <cstdio>
#include <cerrno>

bool SpriteManager::init() {
    esp_vfs_littlefs_conf_t conf = {};
    conf.base_path = "/littlefs";
    conf.partition_label = "storage";
    conf.format_if_mount_failed = true;
    conf.dont_mount = false;
    
    esp_err_t ret = esp_vfs_littlefs_register(&conf);
    if (ret != ESP_OK) {
        ESP_LOGE("LITTLEFS", "Failed to mount LittleFS (%s)", esp_err_to_name(ret));
        return false;
    }
    return true;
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

    char path[64];
    if (slot == FileSlot::ACTIVE)
    {
        snprintf(path, sizeof(path), "/littlefs/pokemon/sprites/active.bin");
    }
    else
    {
        snprintf(path, sizeof(path), "/littlefs/pokemon/sprites/slot%u.bin", static_cast<unsigned int>(slot));
    }

    FILE *file = fopen(path, "rb");
    if (file == nullptr) {
        if (errno == ENOENT) {
            ESP_LOGI("SPRITE", "File doesn't exist");
        } else ESP_LOGI("SPRITE", "Failed to load file");
        return false;
    }

    fseek(file, 0, SEEK_END);
    long fsize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    if (fsize != sizeof(spriteBuffer)) {
        fclose(file);
        ESP_LOGI("SPRITE", "Not correct sizes: %d and %d", fsize, sizeof(spriteBuffer));
        return false;
    }

    size_t bytesRead = fread(&spriteBuffer, sizeof(spriteBuffer), 1, file);
    fclose(file);
    
    ESP_LOGI("SPRITE", "Read %u of %u bytes",
         (unsigned)bytesRead, (unsigned)sizeof(spriteBuffer));
    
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