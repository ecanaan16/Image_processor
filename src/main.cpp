#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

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
        cout << "Project 2: Image Processing, Fall 2025" << endl;
        cout<<endl;
        cout << "Usage:" << endl;
        cout << "\t" << argv[0] << " [output]";
        cout << " [firstImage]";
        cout << " [method] [...]" << endl;

    }

    else if (args[1].find(".tga") == string::npos) {
        cerr << "Invalid file name." << endl;
        exit(0);
    }

    else if (args[2].find(".tga") == string::npos) {
        cerr << "Invalid file name." << endl;
        exit(0);
    }

    else {
        ifstream file(args[2]);
        if (!file.is_open()) {
            cerr << "File does not exist." << endl;
            exit(0);
        }
    }


    Image trackingImage = Image();
    trackingImage.ReadTGA(args[2]);

    int i = 3;
    while (i < args.size()){

            if (find(methods.begin(), methods.end(),args[i]) == methods.end()) {
                cout << "Invalid method name." << endl;
                exit(0);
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

            else if (args[i] == "addred") {
                if (i+1 >= args.size()) {
                    cerr<< "Missing argument." << endl;
                    exit(0);
                }
                int intVal;
                try {
                    intVal = stoi(args[i+1]);
                }
                catch (invalid_argument e) {
                    cerr << "Invalid argument, expected number."<< endl;
                    exit(0);
                }
                trackingImage.AddRed(intVal);
                i+=2;
            }

            else if (args[i] == "addgreen") {
                if (i+1 >= args.size()) {
                    cerr<< "Missing argument." << endl;
                    exit(0);
                }
                int intVal;
                try {
                    intVal = stoi(args[i+1]);
                }
                catch (invalid_argument e) {
                    cerr << "Invalid argument, expected number."<< endl;
                    exit(0);
                }
                trackingImage.AddGreen(intVal);
                i+=2;
            }

            else if (args[i] == "addblue") {
                if (i+1 >= args.size()) {
                    cerr<< "Missing argument." << endl;
                    exit(0);
                }
                int intVal;
                try {
                    intVal = stoi(args[i+1]);
                }
                catch (invalid_argument e) {
                    cerr << "Invalid argument, expected number."<< endl;
                    exit(0);
                }

                trackingImage.AddBlue(intVal);
                i+=2;
            }

            else if (args[i] == "scalered") {
                if (i+1 >= args.size()) {
                    cerr<< "Missing argument." << endl;
                    exit(0);
                }
                int intVal;
                try {
                    intVal = stoi(args[i+1]);
                }
                catch (invalid_argument e) {
                    cerr << "Invalid argument, expected number."<< endl;
                    exit(0);
                }

                trackingImage.ScaleRed(intVal);
                i+=2;
            }

            else if (args[i] == "scalegreen") {
                if (i+1 >= args.size()) {
                    cerr<< "Missing argument." << endl;
                    exit(0);
                }
                int intVal;
                try {
                    intVal = stoi(args[i+1]);
                }
                catch (invalid_argument e) {
                    cerr << "Invalid argument, expected number."<< endl;
                    exit(0);
                }
                trackingImage.ScaleGreen(intVal);
                i+=2;
            }

            else if (args[i] == "scaleblue") {
                if (i+1 >= args.size()) {
                    cerr<< "Missing argument." << endl;
                    exit(0);
                }
                int intVal;
                try {
                    intVal = stoi(args[i+1]);
                }
                catch (invalid_argument e) {
                    cerr << "Invalid argument, expected number."<< endl;
                    exit(0);
                }
                trackingImage.ScaleBlue(intVal);
                i+=2;
            }

            else if (args[i] == "multiply") {
                if (i+1 >= args.size()|| find(methods.begin(), methods.end(), args[i+1]) != methods.end()) {
                    cout << "Missing argument." << endl;
                    exit(0);
                }

                if (args[i+1].find(".tga") == string::npos) {
                    cout << "Invalid argument, invalid file name." << endl;
                    exit(0);
                }

                ifstream file(args[i+1]);
                Image lowerLayer = Image();
                lowerLayer.ReadTGA(args[i+1]);
                trackingImage.Multiply(lowerLayer);
                i+=2;
            }

            else if (args[i] == "subtract") {
                if (i+1 >= args.size()||find(methods.begin(), methods.end(), args[i+1]) != methods.end()) {
                    cout << "Missing argument." << endl;
                    exit(0);
                }

                if (args[i+1].find(".tga") == string::npos) {
                    cout << "Invalid argument, invalid file name." << endl;
                    exit(0);
                }

                Image lowerLayer = Image();
                lowerLayer.ReadTGA(args[i+1]);
                trackingImage.Subtract(lowerLayer);
                i+=2;
            }

            else if (args[i] == "overlay") {
                if (i+1 >= args.size()||find(methods.begin(), methods.end(), args[i+1]) != methods.end()) {
                    cout << "Missing argument." << endl;
                    exit(0);
                }

                if (args[i+1].find(".tga") == string::npos) {
                    cout << "Invalid argument, invalid file name." << endl;
                    exit(0);
                }

                Image lowerLayer = Image();
                lowerLayer.ReadTGA(args[i+1]);
                trackingImage.Overlay(lowerLayer);
                i+=2;
            }

            else if (args[i] == "screen") {
                if (i+1 >= args.size()||find(methods.begin(), methods.end(), args[i+1]) != methods.end()) {
                    cout << "Missing argument." << endl;
                    exit(0);
                }
                if (args[i+1].find(".tga") == string::npos) {
                    cout << "Invalid argument, invalid file name." << endl;
                    exit(0);
                }

                Image lowerLayer = Image();
                lowerLayer.ReadTGA(args[i+1]);
                trackingImage.Screen(lowerLayer);
                i+=2;
            }

            else if (args[i] == "combine") {
                if (i+1 >= args.size()||find(methods.begin(), methods.end(), args[i+1]) != methods.end()) {
                    cout << "Missing argument." << endl;
                    exit(0);
                }
                if (i+2 >= args.size()||find(methods.begin(), methods.end(), args[i+2]) != methods.end()) {
                    cout << "Missing argument." << endl;
                    exit(0);
                }
                if (args[i+1].find(".tga") == string::npos) {
                    cout << "Invalid argument, invalid file name." << endl;
                    exit(0);
                }

                Image greenChannel = Image();
                greenChannel.ReadTGA(args[i+1]);

                Image blueChannel = Image();
                blueChannel.ReadTGA(args[i+2]);

                trackingImage.Combine(blueChannel, greenChannel);
                i+=3;
            }
         }
        trackingImage.WriteTGA(args[1]);
    }


