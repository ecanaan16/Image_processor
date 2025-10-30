//
// Created by Edgar Canaan on 10/22/25.
//
#include "header.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

Header::Header() {
    id_length= 0;
    color_map_type = 0;
    image_type= 0;
    color_map_origin= 0;
    color_map_length= 0;
    color_map_depth= 0;
    x_origin= 0;
    y_origin= 0;
    image_width= 0;
    image_height= 0;
    pixel_depth= 0;
    image_descriptor= 0;
}

Header::Header(char id_length, char color_map_type, char image_type, short color_map_origin, short color_map_length, char color_map_depth,
        short x_origin, short y_origin, short image_width, short image_height, char pixel_depth, char image_descriptor) {
    this->id_length= id_length;
    this->color_map_type = color_map_type;
    this->image_type= image_type;
    this->color_map_origin= color_map_origin;
    this->color_map_length= color_map_length;
    this->color_map_depth= color_map_depth;
    this-> x_origin= x_origin;
    this->y_origin= y_origin;
    this->image_width= image_width;
    this->image_height= image_height;
    this->pixel_depth= pixel_depth;
    this->image_descriptor= image_descriptor;
}

short Header::getHeight() {
    return image_height;
}

short Header::getWidth() {
    return image_width;
}

void Header::Display() {
    cout << "id_length= " << (int)id_length << endl;
    cout << "color_map_type= " << (int)color_map_type << endl;
    cout << "image_type= " << (int)image_type << endl;
    cout << "color_map_origin= " << (int) color_map_origin << endl;
    cout << "color_map_length= " << (int)color_map_length << endl;
    cout << "color_map_depth= " << (int)color_map_depth << endl;
    cout << "x_origin= " << (int)x_origin << endl;
    cout << "y_origin= " << (int)y_origin << endl;
    cout << "image_width= " << (int)image_width << endl;
    cout << "image_height= " << (int)image_height << endl;
    cout << "pixel_depth= " << (int)pixel_depth << endl;
    cout << "image_descriptor= " << (int)image_descriptor << endl;
}

Pixel::Pixel() {
    RED = 0;
    BLUE = 0;
    GREEN = 0;
}

Pixel::Pixel(unsigned char BLUE, unsigned char GREEN, unsigned char RED) {
    this->BLUE = BLUE;
    this->GREEN = GREEN;
    this->RED = RED;
}

unsigned char Pixel::GetBlue() {
    return BLUE;
}

unsigned char Pixel::GetGreen() {
    return GREEN;
}

unsigned char Pixel::GetRed() {
    return RED;
}

Pixel Pixel::Normalize(vector<float> unnormalized) {
    vector<unsigned char> normalized;
    for (int i = 0; i < unnormalized.size(); i++) {
        if (unnormalized[i] > 1) {
            normalized.push_back((unsigned char)((1.0 * 255) + 0.5f));
        }
        else if (unnormalized[i] < 0) {
            normalized.push_back((unsigned char)((unnormalized[i] * 0) + 0.5f));
        }
        else {
            normalized.push_back((unsigned char)((unnormalized[i] * 255) + 0.5f));
        }
    }
    return Pixel(normalized[0], normalized[1], normalized[2]);
}

Pixel Pixel::operator*(Pixel& other) {
    vector<float> unnormalized;

    unnormalized.push_back((BLUE/255.0) * ((other.BLUE)/255.0));
    unnormalized.push_back((GREEN/255.0) * ((other.GREEN)/255.0));
    unnormalized.push_back((RED/255.0) * ((other.RED)/255.0));

    return Normalize(unnormalized);
}

Pixel Pixel::operator+(Pixel& other) {
    vector<char> unnormalized;
    vector<unsigned char> normalized;

    unnormalized.push_back((BLUE + other.BLUE));
    unnormalized.push_back((GREEN + other.GREEN));
    unnormalized.push_back((RED + other.RED));

    for (int i = 0; i < unnormalized.size(); i++) {
        if (unnormalized[i] > 255) {
            normalized.push_back(255);
        }
        else if (unnormalized[i] < 0) {
            normalized.push_back(0);
        }
        else {
            normalized.push_back(unnormalized[i]);
        }
    }
    return Pixel(normalized[0], normalized[1], normalized[2]);
}

Pixel Pixel::operator-(Pixel& other) {
    vector<float> unnormalized;
    vector<unsigned char> normalized;

    unnormalized.push_back((BLUE - other.BLUE));
    unnormalized.push_back((GREEN - other.GREEN));
    unnormalized.push_back((RED - other.RED));

    for (int i = 0; i < unnormalized.size(); i++) {
        if (unnormalized[i] > 255) {
            normalized.push_back(255);
        }
        else if (unnormalized[i] < 0) {
            normalized.push_back(0);
        }
        else {
            normalized.push_back((char)unnormalized[i]);
        }
    }
    return Pixel(normalized[0], normalized[1], normalized[2]);
}


Pixel Pixel::ScreenFormula(Pixel& lowerPixel) {

    vector<float> unnormalized;
    unnormalized.push_back(1-((1-(BLUE/255.0)) * (1-(lowerPixel.BLUE)/255.0)));
    unnormalized.push_back(1-((1-(GREEN/255.0)) * (1-(lowerPixel.GREEN)/255.0)));
    unnormalized.push_back(1-((1-(RED/255.0)) * (1-(lowerPixel.RED)/255.0)));

    return Normalize(unnormalized);
}

float Pixel::Overlay1(float channel1, float channel2) {
    return 2* (channel1/255.0 *channel2);
}

float Pixel::Overlay2(float channel1, float channel2) {
    return 1- (2 * (1- channel1/255.0) * (1-channel2));
}

Pixel Pixel::OverlayFormula(Pixel& pixel2) {
    vector<float> intermediate;
    vector<float> unnormalized;

    intermediate.push_back(pixel2.BLUE/255.0);
    intermediate.push_back(pixel2.GREEN/255.0);
    intermediate.push_back(pixel2.RED/255.0);

    if (intermediate[0]<= 0.5) {
        unnormalized.push_back(Overlay1(BLUE,intermediate[0]));
    }
    else {
        unnormalized.push_back(Overlay2(BLUE, intermediate[0]));
    }
    if (intermediate[1] <= 0.5) {
        unnormalized.push_back(Overlay1(GREEN, intermediate[1]));
    }
    else {
        unnormalized.push_back(Overlay2(GREEN, intermediate[1]));
    }
    if (intermediate[2] <= 0.5) {
        unnormalized.push_back(Overlay1(RED, intermediate[2]));
    }
    else {
        unnormalized.push_back(Overlay2(RED, intermediate[2]));
    }
    return Normalize(unnormalized);
}

void Pixel::Display() {
    cout << "B: " << (int)BLUE << endl;
    cout << "G: " << (int)GREEN << endl;
    cout << "R: " << (int)RED << endl;
}

Image::Image() {
    header = Header();
}

int Image::GetPixelSize() {
    return pixels.size();
}

void Image::ReadTGA(const string& path) {
    ifstream file(path, ios_base::binary);

    if (!file.is_open()) {
        cerr << "Error: Input file '"<< path << "' not found." << endl;
        return;
    }

    file.read(reinterpret_cast<char*>(&header.id_length), sizeof(header.id_length));

    file.read(reinterpret_cast<char*>(&header.color_map_type), sizeof(header.color_map_type));

    file.read(reinterpret_cast<char*>(&header.image_type), sizeof(header.image_type));

    file.read(reinterpret_cast<char*>(&header.color_map_origin), sizeof(header.color_map_origin));

    file.read(reinterpret_cast<char*>(&header.color_map_length), sizeof(header.color_map_length));

    file.read(reinterpret_cast<char*>(&header.color_map_depth), sizeof(header.color_map_depth));

    file.read(reinterpret_cast<char*>(&header.x_origin), sizeof(header.x_origin));

    file.read(reinterpret_cast<char*>(&header.y_origin), sizeof(header.y_origin));

    file.read(reinterpret_cast<char*>(&header.image_width), sizeof(header.image_width));

    file.read(reinterpret_cast<char*>(&header.image_height), sizeof(header.image_height));

    file.read(reinterpret_cast<char*>(&header.pixel_depth), sizeof(header.pixel_depth));

    file.read(reinterpret_cast<char*>(&header.image_descriptor), sizeof(header.image_descriptor));

    //header.Display();

    if (header.getWidth() <=0 || header.getHeight() <=0) {
        cerr << "Error: Invalid image dimensions." << endl;
        return;
    }

    for (int i = 0; i < (header.getHeight()*header.getWidth()); i++) {
        char Blue;
        file.read(reinterpret_cast<char*>(&Blue), sizeof(Blue));
        char Green;
        file.read(reinterpret_cast<char*>(&Green), sizeof(Green));
        char Red;
        file.read(reinterpret_cast<char*>(&Red), sizeof(Red));
        Pixel pixel = Pixel(Blue, Green, Red);

        pixels.push_back(pixel);
    }
}

void Image::Multiply(Image& upperLayer, Image& lowerLayer) {
    header = upperLayer.header;

    for (int i = 0; i < upperLayer.GetPixelSize(); i++) {
        Pixel pixel1 = upperLayer.pixels[i];
        Pixel pixel2 = lowerLayer.pixels[i];

        Pixel blended = pixel1 * pixel2;
        pixels.push_back(blended);
    }
}

void Image::Add(Image& upperLayer, Image& lowerLayer) {
    header = upperLayer.header;
    for (int i = 0; i < upperLayer.GetPixelSize(); i++) {
        Pixel pixel1 = upperLayer.pixels[i];
        Pixel pixel2 = lowerLayer.pixels[i];

        Pixel blended = pixel1 + pixel2;
        pixels.push_back(blended);
    }
}

void Image::AddGreenChannel(int num) {
    for (int i = 0; i < pixels.size(); i++) {
        if (pixels[i].GREEN + num > 255) {
            pixels[i].GREEN = 255;
        }
        else {
            pixels[i].GREEN += num;
        }
    }
}

void Image::AddBlueChannel(int num) {
    for (int i = 0; i < pixels.size(); i++) {
        if (pixels[i].BLUE + num > 255) {
            pixels[i].BLUE = 255;
        }
        else {
            pixels[i].BLUE += num;
        }
    }
}

void Image::AddRedChannel(int num) {
    for (int i = 0; i < pixels.size(); i++) {
        if (pixels[i].RED + num > 255) {
            pixels[i].RED = 255;
        }
        else {
            pixels[i].RED += num;
        }
    }
}

void Image::ScaleRed(int num) {
    for (int i = 0; i < pixels.size(); i++) {
        if (pixels[i].RED * num > 255){
            pixels[i].RED = 255;
        }
        else if (pixels[i].RED * num < 0) {
            pixels[i].RED = 0;
        }
        else {
            pixels[i].RED *= num;
        }
    }
}

void Image::ScaleBlue(int num) {
    for (int i = 0; i < pixels.size(); i++) {
        if (pixels[i].BLUE * num > 1) {
            pixels[i].BLUE = 255;
        }
        else if (pixels[i].BLUE * num < 0) {
            pixels[i].BLUE = 0;
        }
        else {
            pixels[i].BLUE *= num;
        }
    }
}

void Image::ScaleGreen(int num) {
    for (int i = 0; i < pixels.size(); i++) {
        if (pixels[i].GREEN * num > 1) {
            pixels[i].GREEN = 255;
        }
        else if (pixels[i].GREEN * num < 0) {
            pixels[i].GREEN = 0;
        }
        else {
            pixels[i].GREEN *= num;
        }
    }
}

void Image::Subtract(Image& upperLayer, Image& lowerLayer) {
    header = upperLayer.header;

    for (int i = 0; i < upperLayer.GetPixelSize(); i++) {
        Pixel pixel1 = upperLayer.pixels[i];
        Pixel pixel2 = lowerLayer.pixels[i];

        Pixel blended = pixel1 - pixel2;
        pixels.push_back(blended);
    }
}

void Image::Screen(Image& upperLayer, Image& lowerLayer) {
    header = upperLayer.header;
    for (int i = 0; i < upperLayer.GetPixelSize(); i++) {
        Pixel pixel1 = upperLayer.pixels[i];
        Pixel pixel2 = lowerLayer.pixels[i];

        Pixel blended = pixel1.ScreenFormula(pixel2);
        pixels.push_back(blended);
    }
}

void Image::Overlay(Image& upperLayer, Image& lowerLayer) {
    header = upperLayer.header;
    for (int i = 0; i < upperLayer.GetPixelSize(); i++) {
        Pixel pixel1 = upperLayer.pixels[i];
        Pixel pixel2 = lowerLayer.pixels[i];
        Pixel blended = pixel1.OverlayFormula(pixel2);
        pixels.push_back(blended);
    }
}

void Image::RedChannel() {
    for (int i = 0; i < pixels.size(); i++) {
        pixels[i].BLUE = pixels[i].RED;
        pixels[i].GREEN = pixels[i].RED;
    }
}

void Image::BlueChannel() {
    for (int i = 0; i < pixels.size(); i++) {
        pixels[i].RED = pixels[i].BLUE;
        pixels[i].GREEN = pixels[i].BLUE;
    }
}

void Image::GreenChannel() {
    for (int i = 0; i < pixels.size(); i++) {
        pixels[i].BLUE = pixels[i].GREEN;
        pixels[i].RED = pixels[i].GREEN;
    }
}

void Image::ChannelCombination(Image &blueChannel, Image &greenChannel, Image &redChannel) {
    header = blueChannel.header;
    for (int i = 0; i < blueChannel.GetPixelSize(); i++) {
        Pixel pixel = Pixel(blueChannel.pixels[i].BLUE, greenChannel.pixels[i].GREEN, redChannel.pixels[i].RED);
        pixels.push_back(pixel);
    }
}

void Image::UpsideDown(Image& other) {
    header = other.header;
    for (int i = other.pixels.size() - 1; i >= 0; i--) {
         pixels.push_back(other.pixels[i]);
    }
}


void Image::Display() {
   // header.Display();
    // for (int i = 0; i < pixels.size(); i++) {
    //     pixels[i].Display();
    //     cout << endl;
    // }

    header.Display();

}

void Image::WriteTGA(const string& path) {
    ofstream file(path, ios_base::binary);

    file.write(reinterpret_cast<char*>(&header.id_length), sizeof(header.id_length));

    file.write(reinterpret_cast<char*>(&header.color_map_type), sizeof(header.color_map_type));

    file.write(reinterpret_cast<char*>(&header.image_type), sizeof(header.image_type));

    file.write(reinterpret_cast<char*>(&header.color_map_origin), sizeof(header.color_map_origin));

    file.write(reinterpret_cast<char*>(&header.color_map_length), sizeof(header.color_map_length));

    file.write(reinterpret_cast<char*>(&header.color_map_depth), sizeof(header.color_map_depth));

    file.write(reinterpret_cast<char*>(&header.x_origin), sizeof(header.x_origin));

    file.write(reinterpret_cast<char*>(&header.y_origin), sizeof(header.y_origin));

    file.write(reinterpret_cast<char*>(&header.image_width), sizeof(header.image_width));

    file.write(reinterpret_cast<char*>(&header.image_height), sizeof(header.image_height));

    file.write(reinterpret_cast<char*>(&header.pixel_depth), sizeof(header.pixel_depth));

    file.write(reinterpret_cast<char*>(&header.image_descriptor), sizeof(header.image_descriptor));


    for (int i = 0; i < (header.getHeight()*header.getWidth()); i++) {

        file.write(reinterpret_cast<char*>(&pixels[i].BLUE), sizeof(pixels[i].BLUE));

        file.write(reinterpret_cast<char*>(&pixels[i].GREEN), sizeof(pixels[i].GREEN));

        file.write(reinterpret_cast<char*>(&pixels[i].RED), sizeof(pixels[i].RED));
    }

}