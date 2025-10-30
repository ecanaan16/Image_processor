//
// Created by Edgar Canaan on 10/21/25.
//
#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Header {
    char id_length; //length of image id
    char color_map_type; //is color map present?
    char image_type; //indicates type (grayscale, truecolor, etc.)
    short color_map_origin; //starting index of color map
    short color_map_length; //length of map
    char color_map_depth; //bit depth num of pixels to describe color
    short x_origin; //horiz image origin
    short y_origin; //vert image origin
    short image_width; //width in pixels
    short image_height; // height in pixels
    char pixel_depth; //depth of each pixel
    char image_descriptor; //metadata

    short getWidth();
    short getHeight();

    void Display();

    Header();
    Header(char id_length, char color_map_type, char image_type, short color_map_origin, short color_map_length, char color_map_depth,
        short x_origin, short y_origin, short image_width, short image_height, char pixel_depth, char image_descriptor);
};

struct Pixel {
    unsigned char BLUE;
    unsigned char GREEN;
    unsigned char RED;

    Pixel();
    Pixel(unsigned char BLUE, unsigned char GREEN, unsigned char RED);

    unsigned char GetBlue();
    unsigned char GetGreen();
    unsigned char GetRed();

    Pixel Normalize(vector<float> unnormalized);

    Pixel operator *(Pixel& other);
    Pixel operator +(Pixel& other);
    Pixel operator -(Pixel& other);
    Pixel ScreenFormula(Pixel& lowerPixel);
    Pixel OverlayFormula(Pixel& pixel2);

    float Overlay1(float channel1, float channel2);
    float Overlay2(float channel1, float channel2);

    void Display();
};

struct Image {
    Header header;
    vector<Pixel> pixels;

    Image();
    void ReadTGA(const string& file);
    void Display();

    void Multiply(Image& upperLayer, Image& lowerLayer);
    void ScaleRed(int num);
    void ScaleBlue(int num);
    void ScaleGreen(int num);

    void Add(Image& upperLayer, Image& lowerLayer);
    void AddGreenChannel(int num);
    void AddBlueChannel(int num);
    void AddRedChannel(int num);

    void Subtract(Image& upperLayer, Image& lowerLayer);
    void Screen(Image& upperLayer, Image& lowerLayer);
    void Overlay(Image& upperLayer, Image& lowerLayer);
    void WriteTGA(const string& file);

    void RedChannel();
    void BlueChannel();
    void GreenChannel();

    void ChannelCombination(Image& blueChannel, Image& greenChannel, Image& redChannel);

    void UpsideDown(Image& other);

    int GetPixelSize();
};