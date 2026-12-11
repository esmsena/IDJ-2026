#include "Resources.h"

#include <iostream>
#include <unordered_map>

#include "Game.h"

namespace {
std::unordered_map<std::string, std::shared_ptr<SDL_Texture>> imageTable;
std::unordered_map<std::string, std::shared_ptr<Mix_Music>> musicTable;
std::unordered_map<std::string, std::shared_ptr<Mix_Chunk>> soundTable;
std::unordered_map<std::string, std::shared_ptr<TTF_Font>> fontTable;

std::string ResourcePath(const std::string& file) {
    return file.rfind("Recursos/", 0) == 0 ? file : "Recursos/" + file;
}

template <typename T>
void ClearUnused(std::unordered_map<std::string, std::shared_ptr<T>>& table) {
    for (auto iterator = table.begin(); iterator != table.end();) {
        if (iterator->second.use_count() == 1) {
            iterator = table.erase(iterator);
        } else {
            ++iterator;
        }
    }
}
}

std::shared_ptr<SDL_Texture> Resources::GetImage(const std::string& file) {
    const std::string path = ResourcePath(file);
    const auto found = imageTable.find(path);
    if (found != imageTable.end()) return found->second;

    SDL_Texture* texture = IMG_LoadTexture(Game::GetInstance().GetRenderer(), path.c_str());
    if (texture == nullptr) {
        std::cerr << "Nao foi possivel carregar a imagem '" << path
                  << "': " << IMG_GetError() << '\n';
        return nullptr;
    }

    const std::shared_ptr<SDL_Texture> resource(texture, [](SDL_Texture* t) { SDL_DestroyTexture(t); });
    imageTable.emplace(path, resource);
    return resource;
}

std::shared_ptr<Mix_Music> Resources::GetMusic(const std::string& file) {
    const std::string path = ResourcePath(file);
    const auto found = musicTable.find(path);
    if (found != musicTable.end()) return found->second;

    Mix_Music* music = Mix_LoadMUS(path.c_str());
    if (music == nullptr) {
        std::cerr << "Nao foi possivel carregar a musica '" << path
                  << "': " << Mix_GetError() << '\n';
        return nullptr;
    }

    const std::shared_ptr<Mix_Music> resource(music, [](Mix_Music* m) { Mix_FreeMusic(m); });
    musicTable.emplace(path, resource);
    return resource;
}

std::shared_ptr<Mix_Chunk> Resources::GetSound(const std::string& file) {
    const std::string path = ResourcePath(file);
    const auto found = soundTable.find(path);
    if (found != soundTable.end()) return found->second;

    Mix_Chunk* sound = Mix_LoadWAV(path.c_str());
    if (sound == nullptr) {
        std::cerr << "Nao foi possivel carregar o som '" << path
                  << "': " << Mix_GetError() << '\n';
        return nullptr;
    }

    const std::shared_ptr<Mix_Chunk> resource(sound, [](Mix_Chunk* c) { Mix_FreeChunk(c); });
    soundTable.emplace(path, resource);
    return resource;
}

std::shared_ptr<TTF_Font> Resources::GetFont(const std::string& file, int size) {
    const std::string path = ResourcePath(file);
    // A mesma fonte em outro tamanho e outra instancia, entao o tamanho entra na chave.
    const std::string key = path + std::to_string(size);
    const auto found = fontTable.find(key);
    if (found != fontTable.end()) return found->second;

    TTF_Font* font = TTF_OpenFont(path.c_str(), size);
    if (font == nullptr) {
        std::cerr << "Nao foi possivel carregar a fonte '" << path
                  << "': " << TTF_GetError() << '\n';
        return nullptr;
    }

    const std::shared_ptr<TTF_Font> resource(font, [](TTF_Font* f) { TTF_CloseFont(f); });
    fontTable.emplace(key, resource);
    return resource;
}

void Resources::ClearImages() {
    ClearUnused(imageTable);
}

void Resources::ClearMusics() {
    ClearUnused(musicTable);
}

void Resources::ClearSounds() {
    ClearUnused(soundTable);
}

void Resources::ClearFonts() {
    ClearUnused(fontTable);
}
