#include "pokemon_data.h"

bool getPokemonByFileSlot(Pokemon &pokemon, FileSlot slot)
{
    if (slot == NONE)
    {
        return false;
    }
    char path[32];
    if (slot == ACTIVE)
    {
        snprintf(path, sizeof(path), "/littlefs/pokemon/active.bin");
    }
    else
    {
        snprintf(path, sizeof(path), "/littlefs/pokemon/slot%d.bin", static_cast<int>(slot));
    }

    FILE *file = fopen(path, "rb");
    if (file == nullptr) {
       return false;
    }

    fseek(file, 0, SEEK_END);
    long fsize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    if (fsize != sizeof(pokemon)) {
        fclose(file);
        return false;
    }

    size_t itemsRead = fread(&pokemon, sizeof(pokemon), 1, file);
    fclose(file);

    return itemsRead == 1;
}

bool getPokemonByDexId(Pokemon &pokemon, uint16_t dex_id)
{
    for (FileSlot slot = SLOT1; slot <= SLOT15; slot = static_cast<FileSlot>(static_cast<uint8_t>(slot) + 1))
    {
        if (getPokemonByFileSlot(pokemon, static_cast<FileSlot>(slot)))
        {
            if (pokemon.dex_id == dex_id)
            {
                return true;
            }
        }
    }
    return false;
}

uint8_t getAllCatchablePokemon(Pokemon *pokemonArray, uint8_t maxSize)
{
    uint8_t count = 0;
    for (FileSlot slot = SLOT1; slot <= SLOT15; slot = static_cast<FileSlot>(static_cast<uint8_t>(slot) + 1))
    {
        if (count >= maxSize)
        {
            break;
        }

        Pokemon pokemon;
        if (getPokemonByFileSlot(pokemon, slot))
        {
            pokemonArray[count++] = pokemon;
        }
    }
    return count;
}