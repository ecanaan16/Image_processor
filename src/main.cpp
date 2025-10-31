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

    //increasing space complexity...
    for (int i = 1; i < argc; i++) {
        args.push_back(argv[i]);
    }

    if (argc == 0 || args[0] == "--help") {
        cout << "Project 2: Image Processing, Fall 2023" << endl;
        cout << "Usage:" << endl;
        cout << "\t" << argv[0] << " [output]";
        cout << " [method] [...]" << endl;

    }

    else if (args[0].find(".tga") == string::npos) {
        cout<< "HI";
        cerr << "Invalid file name." << endl;
    }

    else if (args[1].find(".tga") == string::npos) {
        cerr << "Invalid file name." << endl;
    }

    else {
        Image trackingImage = Image();
        trackingImage.ReadTGA(args[1]);

        int i = 2;
        while (i < args.size()){

            if (find(methods.begin(), methods.end(),args[i]) == methods.end()) {
                cerr << "Invalid method name.";
            }

            else {
                if(find(methods.begin(), methods.end(),args[i+1]) != methods.end()) {
                    cerr << "Missing Argument";
                }

                else if (args[i+1].find(".tga") == string::npos) {
                    int intVal;

                    try {
                        intVal = stoi(args[i+1]);
                    }
                    catch (invalid_argument &a){
                        cerr << "Invalid argument, expected a number.";
                    }

                    if (args[i] == "addred") {
                        trackingImage.AddRed(intVal);
                        i+=2;
                    }

                    else if (args[i] == "addgreen") {
                        trackingImage.AddGreen(intVal);
                        i+=2;
                    }

                    else if (args[i] == "addblue") {
                        trackingImage.AddBlue(intVal);
                        i+=2;
                    }

                    else if (args[i] == "scalered") {
                        trackingImage.ScaleRed(intVal);
                        i+=2;
                    }

                    else if (args[i] == "scalegreen") {
                        trackingImage.ScaleGreen(intVal);
                        i+=2;
                    }

                    else if (args[i] == "scaleblue") {
                        trackingImage.ScaleBlue(intVal);
                        i+=2;
                    }
                    else {
                        cerr << "Invalid argument, invalid filename";
                    }
                }

                ifstream file(args[i+1]);
                if (!file.is_open()) {
                    cerr << "Invalid argument, file does not exist.";
                }

                else if (args[i] == "flip") {
                    trackingImage.UpsideDown();
                    i+=1;
                }

                else if (args[i] == "onlyred") {
                    trackingImage.OnlyRed();
                    i+=1;
                }

                else if (args[i] == "onlygreen") {
                    trackingImage.OnlyGreen();
                    i+=1;
                }

                else if (args[i] == "onlyblue") {
                    trackingImage.OnlyBlue();
                    i+=1;
                }

                else if (args[i] == "multiply") {
                    Image lowerLayer = Image();
                    cout << args[i+1]<<endl;
                    lowerLayer.ReadTGA(args[i+1]);
                    trackingImage.Multiply(lowerLayer);
                    i+=2;
                }

                else if (args[i] == "subtract") {
                    Image lowerLayer = Image();
                    lowerLayer.ReadTGA(args[i+1]);
                    trackingImage.Subtract(lowerLayer);
                    i+=2;
                }

                else if (args[i] == "overlay") {
                    Image lowerLayer = Image();
                    lowerLayer.ReadTGA(args[i+1]);
                    trackingImage.Overlay(lowerLayer);
                    i+=2;
                }

                else if (args[i] == "screen") {
                    Image lowerLayer = Image();
                    lowerLayer.ReadTGA(args[i+1]);
                    trackingImage.Screen(lowerLayer);
                    i+=2;
                }

                else if (args[i] == "combine") {
                    Image greenChannel = Image();
                    greenChannel.ReadTGA(args[i+1]);

                    Image blueChannel = Image();
                    blueChannel.ReadTGA(args[i+2]);

                    trackingImage.Combine(blueChannel, greenChannel);
                    i+=3;
                }
            }
        }
        trackingImage.WriteTGA(args[0]);
    }
}
