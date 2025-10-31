makefile_rule:
	g++ -std=c++11 -o project2.out src/main.cpp src/header.cpp

run:
	./project2.out ./src/new.tga ./src/input/layer1.tga multiply ./src/input/pattern1.tga