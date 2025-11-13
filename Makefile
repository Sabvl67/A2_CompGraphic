CXX = g++
CXXFLAGS = -O2 -std=c++14

# macOS OpenGL/GLUT libraries
UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
    LIBS = -framework OpenGL -framework GLUT
else
    LIBS = -lGL -lGLU -lglut
endif

# View matrix program (Part A1)
view_matrix: src/view_matrix.cpp
	$(CXX) $(CXXFLAGS) -o view_matrix src/view_matrix.cpp

# Back-face culling program (Part A2)
backface: src/backface.cpp
	$(CXX) $(CXXFLAGS) -o backface src/backface.cpp

# Custom camera, painter, and zbuffer program (Parts B1, B2 & B3)
camera: src/main.cpp src/camera.cpp src/camera.h src/painter.cpp src/painter.h src/zbuffer.cpp src/zbuffer.h
	$(CXX) $(CXXFLAGS) -o camera src/main.cpp src/camera.cpp src/painter.cpp src/zbuffer.cpp $(LIBS)

# Build all programs
all: view_matrix backface camera

clean:
	rm -f view_matrix backface camera

.PHONY: clean all
