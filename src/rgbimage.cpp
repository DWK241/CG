#include "rgbimage.h"
#include "color.h"
#include "assert.h"
#include <cstdio>

using namespace std;

template <typename T>
T clamp(T value, T min, T max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

Color RGBImage::getPixelColorClamped(int x, int y) const {
    x = clamp(x, 0, static_cast<int>(width()) - 1);
    y = clamp(y, 0, static_cast<int>(height()) - 1);
    return getPixelColor(x, y);
}


RGBImage::RGBImage(unsigned int Width, unsigned int Height)
{
    this->m_Width = Width;
    this->m_Height = Height;
    this->m_Image = new Color[Width * Height];
}

RGBImage::~RGBImage()
{
        delete m_Image;
}

void RGBImage::setBoundry(unsigned int &x, unsigned int &y) const {
    if (x >= width()) {
        x = m_Width - 1; 
    }else if(x < 0) {
        x = 0;
    }
     if (y >= height()) {
        y = m_Height - 1;
    }
    else if (y < 0) {
        y = 0;
    }
}

RGBImage& RGBImage::GaussFilter(RGBImage& dst, const RGBImage& src, float factor) {
    assert(dst.width() == src.width() && dst.height() == src.height());
    RGBImage Tmp(src.width(), src.height());

    float gauss[7] = { 0.006f, 0.061f, 0.242f, 0.383f, 0.242f, 0.061f, 0.006f };

    for (int i = 0; i < src.height(); ++i) {
        for (int j = 0; j < src.width(); ++j) {
            Color g(0, 0, 0);
            // horizontal
            for (int k = 0; k < 7; ++k)
                g += src.getPixelColorClamped(j - k - 3, i) * gauss[k];
            Tmp.setPixelColor(j, i, g);
        }
    }
    for (int i = 0; i < src.height(); ++i) {
        for (int j = 0; j < src.width(); ++j) {
            Color g(0, 0, 0);
            // vertical
            for (int k = 0; k < 7; ++k)
                g += Tmp.getPixelColorClamped(j, i - k - 3) * gauss[k];
            dst.setPixelColor(j, i, g);
        }
    }

    return dst;
}
Color RGBImage::clampColor(const Color& c) {
    return Color(
        clamp(c.R, 0.0f, 1.0f),
        clamp(c.G, 0.0f, 1.0f),
        clamp(c.B, 0.0f, 1.0f)
    );
}

static const int K1[3][3] = {
    { 1,  0, -1},
    { 2,  0, -2},
    { 1,  0, -1}
};

RGBImage& RGBImage::SobelFilter(RGBImage& dst, const RGBImage& src, float factor) {

    assert(dst.m_Width == src.m_Width && dst.m_Height == src.m_Height);

    for (int x = 0; x < src.m_Width; x++) {
        for (int y = 0; y < src.m_Height; y++) {

            Color U;
            Color V;
            for (int j = 0; j < 3; j++) {
                for (int i = 0; i < 3; i++) {
                    U = U + src.getPixelColor(x - i - 1, y - j - 1) * K1[i][j];
                    V = V + src.getPixelColor(x - i - 1, y - j - 1) * K1[i][j];
                }
            }
            Color S = S.S(U,V) * factor;
            dst.setPixelColor(x, y, S);
        }
    }

    return dst;
}

void RGBImage::setPixelColor( unsigned int x, unsigned int y, const Color& c)
{ 
   
    setBoundry(x, y);
    this->m_Image[x + width() * y].R = c.R;
    this->m_Image[x + width() * y].G = c.G;
    this->m_Image[x + width() * y].B = c.B;
}

const Color& RGBImage::getPixelColor(unsigned int x, unsigned int y) const
{
    setBoundry(x, y);
    return this->m_Image[x + width() * y];
}

unsigned int RGBImage::width() const
{
    return this->m_Width;
}

unsigned int RGBImage::height() const
{
    return this->m_Height;
}

unsigned char RGBImage::convertColorChannel(float v)
{
    if (v > 1.0f) {
        v = 1.0f;
    }
    else if (v < 0) {
        v = 0;
    }
    return static_cast<unsigned char>(v * 255.0f);
}

bool RGBImage::saveToDisk(const char* Filename)
{
    FILE* file = fopen(Filename, "wb"); 
    if (!file) {
        return false;
    }

    int rowPadding = (4 - (m_Width * 3) % 4) % 4;
    unsigned char fileHeader[14] = { 0 };
    fileHeader[0] = 'B';  
    fileHeader[1] = 'M';
    unsigned int fileSize = 14 + 40 + (m_Width * 3 + rowPadding) * m_Height;  
    fileHeader[2] = fileSize & 0xFF;
    fileHeader[3] = (fileSize >> 8) & 0xFF;
    fileHeader[4] = (fileSize >> 16) & 0xFF;
    fileHeader[5] = (fileSize >> 24) & 0xFF;
    fileHeader[10] = 54; 


    fwrite(fileHeader, sizeof(unsigned char), 14, file);

    unsigned char dibHeader[40] = { 0 };
    dibHeader[0] = 40;  
    dibHeader[4] = m_Width & 0xFF;
    dibHeader[5] = (m_Width >> 8) & 0xFF;
    dibHeader[6] = (m_Width >> 16) & 0xFF;
    dibHeader[7] = (m_Width >> 24) & 0xFF;

    int signedHeight = static_cast<int>(m_Height);
    dibHeader[8] = signedHeight & 0xFF;
    dibHeader[9] = (signedHeight >> 8) & 0xFF;
    dibHeader[10] = (signedHeight >> 16) & 0xFF;
    dibHeader[11] = (signedHeight >> 24) & 0xFF;

    dibHeader[12] = 1;
    dibHeader[14] = 24; 

    fwrite(dibHeader, sizeof(unsigned char), 40, file);

    for (int y = m_Height - 1; y >= 0; --y) {
        for (unsigned int x = 0; x < m_Width; ++x) {
            const Color& pixel = getPixelColor(x, y);
            unsigned char bgr[3];
            bgr[0] = convertColorChannel(pixel.B);  
            bgr[1] = convertColorChannel(pixel.G);  
            bgr[2] = convertColorChannel(pixel.R);
            fwrite(bgr, sizeof(unsigned char), 3, file);
        }
        unsigned char padding[3] = { 0, 0, 0 };
        fwrite(padding, sizeof(unsigned char), rowPadding, file);
    }

    
    fclose(file);

    return true;
}
