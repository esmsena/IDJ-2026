#include "Text.h"

#include <iostream>

#include "Camera.h"
#include "Game.h"
#include "GameObject.h"
#include "Resources.h"

Text::Text(GameObject& associated, const std::string& fontFile, int fontSize, TextStyle style,
           const std::string& text, SDL_Color color, float blinkTime)
    : Component(associated), font(), texture(nullptr), text(text), style(style),
      fontFile(fontFile), fontSize(fontSize), color(color), blinkTime(blinkTime), visible(true) {
    RemakeTexture();
}

Text::~Text() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
    }
}

void Text::Update(float dt) {
    if (blinkTime <= 0.0f) {
        return;
    }

    blinkTimer.Update(dt);
    if (blinkTimer.Get() > blinkTime) {
        visible = !visible;
        blinkTimer.Restart();
    }
}

void Text::Render() {
    if (texture == nullptr || !visible) {
        return;
    }

    const SDL_Rect clipRect = {0, 0, static_cast<int>(associated.box.w),
                               static_cast<int>(associated.box.h)};
    const SDL_Rect destination = {static_cast<int>(associated.box.x - Camera::pos.x),
                                  static_cast<int>(associated.box.y - Camera::pos.y),
                                  clipRect.w, clipRect.h};
    SDL_RenderCopyEx(Game::GetInstance().GetRenderer(), texture, &clipRect, &destination,
                     associated.angleDeg, nullptr, SDL_FLIP_NONE);
}

void Text::SetText(const std::string& newText) {
    text = newText;
    RemakeTexture();
}

void Text::SetColor(SDL_Color newColor) {
    color = newColor;
    RemakeTexture();
}

void Text::SetStyle(TextStyle newStyle) {
    style = newStyle;
    RemakeTexture();
}

void Text::SetFontFile(const std::string& newFontFile) {
    fontFile = newFontFile;
    RemakeTexture();
}

void Text::SetFontSize(int newFontSize) {
    fontSize = newFontSize;
    RemakeTexture();
}

void Text::RemakeTexture() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    font = Resources::GetFont(fontFile, fontSize);
    if (font == nullptr) return;

    SDL_Surface* surface = nullptr;
    if (style == SOLID) {
        surface = TTF_RenderText_Solid(font.get(), text.c_str(), color);
    } else if (style == SHADED) {
        const SDL_Color black = {0, 0, 0, 255};
        surface = TTF_RenderText_Shaded(font.get(), text.c_str(), color, black);
    } else {
        surface = TTF_RenderText_Blended(font.get(), text.c_str(), color);
    }
    if (surface == nullptr) {
        std::cerr << "Nao foi possivel renderizar o texto: " << TTF_GetError() << '\n';
        return;
    }

    texture = SDL_CreateTextureFromSurface(Game::GetInstance().GetRenderer(), surface);
    if (texture != nullptr) {
        associated.box.w = static_cast<float>(surface->w);
        associated.box.h = static_cast<float>(surface->h);
    }
    SDL_FreeSurface(surface);
}
