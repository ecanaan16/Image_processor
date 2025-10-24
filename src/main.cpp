#include <iostream>
#include <fstream>
#include <string>

#include "output/header.h"
using namespace std;
int main() {

    string layer1 = "input/layer1.tga";
    string pattern1 = "input/pattern1.tga";

    Image topLayer = Image();
    Image bottomLayer = Image();

    topLayer.ReadTGA(layer1);
    bottomLayer.ReadTGA(pattern1);

    Image blend = Image();
    blend.Multiply(topLayer, bottomLayer);

    blend.Display();

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}