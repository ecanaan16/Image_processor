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
    combined1.WriteTGA("output/task1.tga");


    //task two
    Image combined2 = Image();

    Image car = Image();
    car.ReadTGA("input/car.tga");

    Image layer2 = Image();
    layer2.ReadTGA("input/layer2.tga");

    combined2.Subtract(car, layer2);
    //combined2.Display();
    combined2.WriteTGA("output/task2.tga");

    //task 3
    Image pattern2 = Image();
    pattern2.ReadTGA("input/pattern2.tga");

    Image combined3 = Image();
    combined3.Multiply(layer1, pattern2);

    Image text = Image();
    text.ReadTGA("input/text.tga");

    Image combined4 = Image();
    combined4.Screen(combined3, text);
    //combined4.Display();
    combined4.WriteTGA("output/task3.tga");

    //task 4
    Image circles = Image();
    circles.ReadTGA("input/circles.tga");
    Image combined5 = Image();

    combined5.Multiply(layer2, circles);

    Image combined6 = Image();
    combined6.Subtract(combined5, pattern2);
    combined6.WriteTGA("output/task4.tga");

    //task 5
    Image combined7 = Image();
    combined7.Overlay(layer1, pattern1);
    combined7.WriteTGA("output/task5.tga");

    //task 6
    car.AddGreenChannel(200);
    car.WriteTGA("output/task6.tga");

    //task 7
    Image car2 = Image();
    car2.ReadTGA("input/car.tga");


    car2.ScaleRed(4);
    car2.ScaleBlue(0);

    car2.WriteTGA("output/task7.tga");


    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}