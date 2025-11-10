CXX = g++
CXXFLAGS = -O2 -std=c++14

# View matrix program
view_matrix: src/view_matrix.cpp
	$(CXX) $(CXXFLAGS) -o view_matrix src/view_matrix.cpp

clean:
	rm -f view_matrix

.PHONY: clean
