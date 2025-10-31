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
    vector<string> numMethods = {"addred", "addblue", "addgreen", "scalered", "scaleblue",
    "scalegreen"};
    bool error = false;

    //increasing space complexity...
    for (int i = 0; i < argc; i++) {
        args.push_back(argv[i]);
    }

    if (argc == 1 || args[1] == "--help") {
        cout << "Project 2: Image Processing, Fall 2023" << endl;
        cout << "Usage:" << endl;
        cout << "\t" << argv[0] << " [output]";
        cout << " [method] [...]" << endl;

    }

    else if (args[1].find(".tga") == string::npos) {
        cerr << "Invalid file name." << endl;
    }

    else if (args[2].find(".tga") == string::npos) {
        cerr << "Invalid file name." << endl;
    }

    else {
        Image trackingImage = Image();
        trackingImage.ReadTGA(args[2]);

        int i = 3;
        while (i < args.size()){

            if (find(methods.begin(), methods.end(),args[i]) == methods.end()) {
                cout << "Invalid method name." << endl;
                error = true;
                break;
            }

            if (args[i] == "flip") {
                trackingImage.Flip();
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

            else {

                if (i+1 == args.size() || (find(methods.begin(), methods.end(),args[i]) != methods.end())
                && (find(methods.begin(), methods.end(),args[i+1]) != methods.end())) {
                    cerr << "Missing Argument." << endl;
                    error = true;
                    break;
                }

                if (args[i+1].find(".tga") == string::npos) {
                    int intVal;

                    try {
                        intVal = stoi(args[i+1]);
                    }
                    catch (invalid_argument &a){
                        if (find(numMethods.begin(), numMethods.end(), args[i]) != numMethods.end()) {
                            cerr << "Invalid argument, expected a number."<< endl;
                        }
                        else {
                            cerr << "Invalid argument, invalid file name." << endl;
                        }
                        error = true;
                        break;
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
                            cerr << "Invalid argument, invalid filename." << endl;
                            error = true;
                            break;
                        }
                    }

                    else {
                        ifstream file(args[i+1]);
                        if (!file.is_open()) {
                            cerr << "Invalid argument, file does not exist."<< endl;
                            error = true;
                            break;
                        }

                        else if (args[i] == "multiply") {
                            Image lowerLayer = Image();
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

            }
        if (!error) {
            trackingImage.WriteTGA(args[1]);
        }
    }
}
