#pragma once

struct cpu_font;
struct cpu_texture;

namespace TextureUtils{
bool createTextureWithText(cpu_texture* pTexture, cpu_font* pFont, const char* text, int align = 0, void* pTint = nullptr);

void fillBackground(cpu_texture* pTexture, unsigned char r, unsigned char g, unsigned char b);

bool drawTextInRect(cpu_texture* pTexture, cpu_font* pFont, const char* text, int rectX, int rectY, int rectW, int rectH, int align = 0, void* pTint = nullptr);
}//namespace