//
// Created by Edgar Canaan on 10/21/25.
//
#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

#ifndef IMAGE_PROCESSING_SPRING_2024_HEADER_H
#define IMAGE_PROCESSING_SPRING_2024_HEADER_H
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


    Header();
    Header(char id_length, char color_map_type, char image_type, short color_map_origin, short color_map_length, char color_map_depth,
        short x_origin, short y_origin, short image_width, short image_height, char pixel_depth, char image_descriptor);
};

struct Data {
    unsigned char BLUE;
    unsigned char GREEN;
    unsigned char RED;
};

struct Image {
    Header header;
    vector<Data> pixelData;

    Image();
    Image(Header header, vector<Data> pixelData);
    Image ReadTGA(const string& path);
};



#endif //IMAGE_PROCESSING_SPRING_2024_HEADER_H