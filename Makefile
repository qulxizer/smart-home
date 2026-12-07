.PHONY: build-run build run test

build-run: build run

build:
	mkdir -p build/
	g++ main.cpp -o ./build/app

run:
	./build/app
test:
	 g++ -std=c++17 test.cpp -o test && ./test
