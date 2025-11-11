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

# Custom camera program (Part B1)
camera: src/main.cpp src/camera.cpp src/camera.h
	$(CXX) $(CXXFLAGS) -o camera src/main.cpp src/camera.cpp $(LIBS)

# Build all programs
all: view_matrix backface camera

clean:
	rm -f view_matrix backface camera

.PHONY: clean all
