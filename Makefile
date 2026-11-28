CXXFLAGS += $(shell pkg-config --cflags sdl3 lua)
LDFLAGS  += $(shell pkg-config --libs sdl3 lua)

main: src/main.cpp
	g++ $(CXXFLAGS) src/main.cpp -o main $(LDFLAGS)

clean:
	rm -f main mian.exe