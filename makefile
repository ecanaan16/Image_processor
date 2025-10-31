makefile_rule:
	g++ -std=c++11 -o project2.out src/main.cpp src/header.cpp

run:
	./project2.out task11.tga input/layer1.tga multiply input/pattern1.tga
	./project2.out task12.tga input/layer1.tga flip
	./project2.out task13.tga input/layer1.tga subtract input/layer2.tga

	./project2.out task14.tga input/car.tga flip flip flip flip
	./project2.out task15.tga input/car.tga subtract input/layer1.tga multiply input/circles.tga flip
	./project2.out task16.tga input/car.tga scaleblue 3 scalered 2 scalegreen 0