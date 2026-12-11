#ifndef TEXT_H
#define TEXT_H

#include <memory>
#include <string>

#include "Component.h"
#include "SDL_include.h"
#include "Timer.h"

class Text : public Component {
public:
    enum TextStyle { SOLID, SHADED, BLENDED };

    // blinkTime: segundos que o texto fica visivel e depois escondido (0 = nao pisca).
    Text(GameObject& associated, const std::string& fontFile, int fontSize, TextStyle style,
         const std::string& text, SDL_Color color, float blinkTime = 0.0f);
    ~Text() override;

    void Update(float dt) override;
    void Render() override;

    void SetText(const std::string& text);
    void SetColor(SDL_Color color);
    void SetStyle(TextStyle style);
    void SetFontFile(const std::string& fontFile);
    void SetFontSize(int fontSize);

    Text(const Text&) = delete;
    Text& operator=(const Text&) = delete;

private:
    void RemakeTexture();

    std::shared_ptr<TTF_Font> font;
    SDL_Texture* texture;
    std::string text;
    TextStyle style;
    std::string fontFile;
    int fontSize;
    SDL_Color color;
    float blinkTime;
    Timer blinkTimer;
    bool visible;
};

#endif
