#include <iostream>
#include <fstream>
#include <string>

#include "output/header.h"
using namespace std;
int main() {

    //task one
    Image combined1 = Image();

    Image layer1 = Image();
    layer1.ReadTGA("input/layer1.tga");


    Image pattern1 = Image();
    pattern1.ReadTGA("input/pattern1.tga");

    combined1.Multiply(layer1, pattern1);
    combined1.WriteTGA("output/combined1.tga");


    //task two
    Image combined2 = Image();

    Image car = Image();
    car.ReadTGA("input/car.tga");

    Image layer2 = Image();
    layer2.ReadTGA("input/layer2.tga");

    combined2.Subtract(car, layer2);
    //combined2.Display();
    combined2.WriteTGA("output/combined2.tga");

    //task 3



    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}