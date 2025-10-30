#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "header.h"
using namespace std;

int main(int argc, const char* argv[]) {
    vector<string> args;
    vector<string> methods = {
        "multiply", "subtract", "overlay", "screen",
    "combine", "flip", "onlyred", "onlyblue", "onlygreen",
    "addred", "addblue", "addgreen", "scalered", "scaleblue",
    "scalegreen"};
    Image trackingImage = Image();


        for (int i = 1; i < argc; i++) {
            args.push_back(argv[i]);
        }

        if (argc == 1 || args[0] == "--help") {
            cout << "Project 2: Image Processing, Fall 2023" << endl;
            cout << "Usage:" << endl;
            cout << "\t" << argv[0] << " [output]";
            cout << " [method] [...]" << endl;
        }

        else if (args[0].find(".tga") == string::npos) {
            cout << "Invalid file name." << endl;
        }

        else if (find(methods.begin(), methods.end(),args[1]) == methods.end()) {
            cout << "Invalid method name.";
        }

        else if (args[0].find(".tga") == string::npos) {
            cout << "Invalid argument, invalid file name.";
        }

        else {
            ifstream file(args[0], ios_base::binary);
            if (!file.is_open()) {
                cout << "Hello there" << endl;
            }

            else {
                if (args[1] == "multiply") {
                    Image upperLayer = Image();
                    upperLayer.ReadTGA(args[0]);

                    Image lowerLayer = Image();
                    lowerLayer.ReadTGA(args[2]);
                    trackingImage.Multiply(upperLayer, lowerLayer);
                    trackingImage.WriteTGA("output.tga");
                }

                else if (args[1] == "subtract") {
                    Image upperLayer = Image();
                    upperLayer.ReadTGA(args[0]);
                    cout<<"hello world";

                    Image lowerLayer = Image();
                    lowerLayer.ReadTGA(args[2]);
                    trackingImage.Subtract(upperLayer, lowerLayer);
                    trackingImage.WriteTGA("output.tga");
                }

                else if (args[1] == "overlay") {
                    Image upperLayer = Image();
                    upperLayer.ReadTGA(args[0]);

                    Image lowerLayer = Image();
                    lowerLayer.ReadTGA(args[2]);
                    trackingImage.Overlay(upperLayer, lowerLayer);
                    trackingImage.WriteTGA("output.tga");
                }

                else if (args[1] == "screen") {
                    Image upperLayer = Image();
                    upperLayer.ReadTGA(args[0]);

                    Image lowerLayer = Image();
                    lowerLayer.ReadTGA(args[2]);
                    trackingImage.Screen(upperLayer, lowerLayer);
                    trackingImage.WriteTGA("output.tga");
                }

                else if (args[1] == "combine") {
                    Image blueChannel = Image();
                    blueChannel.ReadTGA(args[0]);

                    Image greenChannel = Image();
                    greenChannel.ReadTGA(args[2]);

                    Image redChannel = Image();
                    redChannel.ReadTGA(args[3]);

                    trackingImage.ChannelCombination(blueChannel, greenChannel, redChannel);
                    trackingImage.WriteTGA("output.tga");

                }

                else if (args[1] == "flip") {
                    Image image = Image();
                    image.ReadTGA(args[0]);
                    image.UpsideDown();
                }

                else if (args[1] == "onlyred") {
                    Image redChannel = Image();
                    redChannel.ReadTGA(args[0]);

                    redChannel.RedChannel();
                    redChannel.WriteTGA("output.tga");

                }

                else if (args[1] == "onlygreen") {
                    Image greenChannel = Image();
                    greenChannel.ReadTGA(args[0]);

                    greenChannel.GreenChannel();
                    greenChannel.WriteTGA("output.tga");

                }
                else if (args[1] == "onlyblue") {
                    Image blueChannel = Image();
                    blueChannel.ReadTGA(args[0]);

                    blueChannel.BlueChannel();
                    blueChannel.WriteTGA("output.tga");

                }
                else if (args[1] == "addred") {
                    Image image = Image();
                    image.ReadTGA(args[0]);

                    image.AddRedChannel(stoi(args[2]));
                    image.WriteTGA("output.tga");
                }
                else if (args[1] == "addgreen") {
                    Image image = Image();
                    image.ReadTGA(args[1]);

                    image.AddGreenChannel(stoi(args[2]));
                    image.WriteTGA("output.tga");

                }

                else if (args[1] == "addred") {
                    Image image = Image();
                    image.ReadTGA(args[0]);

                    image.AddBlueChannel(stoi(args[2]));
                    image.WriteTGA("output.tga");

                }
                else if (args[1] == "scalered") {
                    Image image = Image();
                    image.ReadTGA(args[0]);

                    image.ScaleRed(stoi(args[2]));
                    image.WriteTGA("output.tga");

                }
                else if (args[1] == "scalegreen") {
                    Image image = Image();
                    image.ReadTGA(args[0]);

                    image.ScaleGreen(stoi(args[2]));
                    image.WriteTGA("output.tga");
                }
                else if (args[1] == "scaleblue") {
                    Image image = Image();
                    image.ReadTGA(args[0]);

                    image.ScaleBlue(stoi(args[2]));
                    image.WriteTGA("output.tga");

                }


            }

        }
    }







    //task one
//      Image combined1 = Image();
//
//      Image layer1 = Image();
//      layer1.ReadTGA("input/layer1.tga");
//
//
//      Image pattern1 = Image();
//      pattern1.ReadTGA("input/pattern1.tga");
//
//     combined1.Multiply(layer1, pattern1);
//     combined1.WriteTGA("output/part1.tga");
//
//
//     //task two
//     Image combined2 = Image();
//
//     Image car = Image();
//     car.ReadTGA("input/car.tga");
//
//     Image layer2 = Image();
//     layer2.ReadTGA("input/layer2.tga");
//
//     combined2.Subtract(car, layer2);
//     //combined2.Display();
//     combined2.WriteTGA("output/part2.tga");
//
//     //task 3
//     Image pattern2 = Image();
//     pattern2.ReadTGA("input/pattern2.tga");
//
//     Image combined3 = Image();
//     combined3.Multiply(layer1, pattern2);
//
//     Image text = Image();
//     text.ReadTGA("input/text.tga");
//
//     Image combined4 = Image();
//     combined4.Screen(combined3, text);
//     //combined4.Display();
//     combined4.WriteTGA("output/part3.tga");
//
//     //task 4
//     Image circles = Image();
//     circles.ReadTGA("input/circles.tga");
//     Image combined5 = Image();
//
//     combined5.Multiply(layer2, circles);
//
//     Image combined6 = Image();
//     combined6.Subtract(combined5, pattern2);
//     combined6.WriteTGA("output/part4.tga");
//
//     //task 5
//     Image combined7 = Image();
//     combined7.Overlay(layer1, pattern1);
//     combined7.WriteTGA("output/part5.tga");
//
//     //task 6
//     car.AddGreenChannel(200);
//     car.WriteTGA("output/part6.tga");
//
//     //task 7
//     Image car2 = Image();
//     car2.ReadTGA("input/car.tga");
//
//     car2.ScaleRed(4);
//     car2.ScaleBlue(0);
//
//     car2.WriteTGA("output/part7.tga");
//
//     //task 8
//     Image car3 = Image();
//     car3.ReadTGA("input/car.tga");
//
//     Image redChannel = car3;
//     redChannel.RedChannel();
//     redChannel.WriteTGA("output/part8_r.tga");
//
//     Image blueChannel = car3;
//     blueChannel.BlueChannel();
//     blueChannel.WriteTGA("output/part8_b.tga");
//
//     Image greenChannel = car3;
//     greenChannel.GreenChannel();
//     greenChannel.WriteTGA("output/part8_g.tga");
//
//     //task 9
//     Image layerRed = Image();
//     layerRed.ReadTGA("input/layer_red.tga");
//
//
//     Image layerBlue = Image();
//     layerBlue.ReadTGA("input/layer_blue.tga");
//
//
//     Image layerGreen = Image();
//     layerGreen.ReadTGA("input/layer_green.tga");
//
//     Image combined8 = Image();
//     combined8.ChannelCombination(layerBlue, layerGreen, layerRed);
//     combined8.WriteTGA("output/part9.tga");
//
//     //task 10
//     Image text2 = Image();
//
//     text2.ReadTGA("input/text2.tga");
//
//     Image flipped = Image();
//     flipped.UpsideDown(text2);
//
//
//     flipped.WriteTGA("output/part10.tga");
//
//     return 0;
//     // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
// }