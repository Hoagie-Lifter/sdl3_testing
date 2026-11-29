CXXFLAGS += $(shell pkg-config --cflags sdl3 sdl3-image lua)
LDFLAGS  += $(shell pkg-config --libs sdl3 sdl3-image lua)

main: src/main.cpp
	g++ $(CXXFLAGS) src/main.cpp -o main $(LDFLAGS)

clean:
	rm -f main mian.exe