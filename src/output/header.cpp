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

Image::Image() {
    header = Header();
}

Image Image::ReadTGA(const string& path) {
    ifstream file(path, ios_base::binary);

    Image image;
    if (!file.is_open()) {
        cerr << "Error: Input file '"<< path << "' not found." << endl;
        return image;
    }
    char id_length;
    file.read(reinterpret_cast<char*>(&id_length), sizeof(id_length));
    char color_map_type;
    file.read(reinterpret_cast<char*>(&color_map_type), sizeof(color_map_type));
    char image_type;
    file.read(reinterpret_cast<char*>(&image_type), sizeof(image_type));
    short color_map_origin;
    file.read(reinterpret_cast<char*>(&color_map_origin), sizeof(color_map_origin));
    short color_map_length;
    file.read(reinterpret_cast<char*>(&color_map_length), sizeof(color_map_length));
    char color_map_depth;
    file.read(reinterpret_cast<char*>(&color_map_depth), sizeof(color_map_depth));
    short x_origin;
    file.read(reinterpret_cast<char*>(&x_origin), sizeof(x_origin));
    short y_origin;
    file.read(reinterpret_cast<char*>(&y_origin), sizeof(y_origin));
    short image_width;
    file.read(reinterpret_cast<char*>(&image_width), sizeof(image_width));
    short image_height;
    file.read(reinterpret_cast<char*>(&image_height), sizeof(image_height));
    char pixel_depth;
    file.read(reinterpret_cast<char*>(&pixel_depth), sizeof(pixel_depth));
    char image_descriptor;
    file.read(reinterpret_cast<char*>(&image_descriptor), sizeof(image_descriptor));

    header = Header(id_length, color_map_type, image_type, color_map_origin, color_map_length, color_map_depth,
        x_origin, y_origin, image_width, image_height, pixel_depth, image_descriptor);

    if (header.getWidth() <=0 || header.getHeight() <=0) {
        cerr << "Error: Invalid image dimensions." << endl;
        return image;
    }

    for (int i = 0; i < (header.getHeight()*header.getWidth()); i++) {
        char Blue;
        file.read(reinterpret_cast<char*>(&Blue), sizeof(Blue));
        char Green;
        file.read(reinterpret_cast<char*>(&Green), sizeof(Green));
        char Red;
        file.read(reinterpret_cast<char*>(&Red), sizeof(Red));
        Data pixel = Data(Blue, Green, Red);
    }

}