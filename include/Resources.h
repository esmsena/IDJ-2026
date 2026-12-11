#ifndef RESOURCES_H
#define RESOURCES_H

#include <memory>
#include <string>

#include "SDL_include.h"

class Resources {
public:
    static std::shared_ptr<SDL_Texture> GetImage(const std::string& file);
    static std::shared_ptr<Mix_Music> GetMusic(const std::string& file);
    static std::shared_ptr<Mix_Chunk> GetSound(const std::string& file);
    static std::shared_ptr<TTF_Font> GetFont(const std::string& file, int size);

    // Liberam so o que nenhum objeto usa mais (a tabela tem a unica copia).
    static void ClearImages();
    static void ClearMusics();
    static void ClearSounds();
    static void ClearFonts();
};

#endif
