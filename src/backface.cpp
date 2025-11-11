#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <string>

using namespace std;

// Simple 3D vector structure
struct Vec3 {
    double x, y, z;

    Vec3(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}

    Vec3 operator-(const Vec3& other) const {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }

    // Cross product
    Vec3 cross(const Vec3& other) const {
        return Vec3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }

    // Dot product
    double dot(const Vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct Triangle {
    int id;
    string face;
    Vec3 v0, v1, v2;

    Triangle(int id, string face, Vec3 v0, Vec3 v1, Vec3 v2)
        : id(id), face(face), v0(v0), v1(v1), v2(v2) {}
};

void printTableRow(const string& face, const Vec3& v0, const Vec3& v1, const Vec3& v2,
                   const Vec3& n, const Vec3& v, double dot_product, const string& visible) {
    // Format: | Face | Vertices | Normal | View | Dot | Visible |
    cout << "| " << setw(14) << face << " | ";

    // Print vertices with proper spacing
    cout << "(" << setw(2) << (int)v0.x << "," << setw(2) << (int)v0.y << "," << setw(2) << (int)v0.z << "), ";
    cout << "(" << setw(2) << (int)v1.x << "," << setw(2) << (int)v1.y << "," << setw(2) << (int)v1.z << "), ";
    cout << "(" << setw(2) << (int)v2.x << "," << setw(2) << (int)v2.y << "," << setw(2) << (int)v2.z << ") | ";

    // Normal vector
    cout << "(" << setw(2) << (int)n.x << "," << setw(2) << (int)n.y << "," << setw(2) << (int)n.z << ") | ";

    // View vector
    cout << "(" << setw(2) << (int)v.x << "," << setw(2) << (int)v.y << "," << setw(2) << (int)v.z << ") | ";

    // Dot product
    cout << setw(4) << (int)dot_product << " | ";

    // Visible Y/N
    cout << setw(3) << visible << " |" << endl;
}

int main() {
    // Cube vertices (side = 2, centered at origin)
    Vec3 v000(-1, -1, -1);  // back-bottom-left
    Vec3 v001(-1, -1,  1);  // front-bottom-left
    Vec3 v010(-1,  1, -1);  // back-top-left
    Vec3 v011(-1,  1,  1);  // front-top-left
    Vec3 v100( 1, -1, -1);  // back-bottom-right
    Vec3 v101( 1, -1,  1);  // front-bottom-right
    Vec3 v110( 1,  1, -1);  // back-top-right
    Vec3 v111( 1,  1,  1);  // front-top-right

    Vec3 E(0, 0, 5);  // Eye position

    // Define 12 triangles (2 per face) - exactly as specified in assignment
    vector<Triangle> triangles;

    // Front face (z = +1)
    triangles.push_back(Triangle(1, "Front (z=+1)", v001, v011, v111));
    triangles.push_back(Triangle(2, "Front (z=+1)", v001, v111, v101));

    // Back face (z = -1)
    triangles.push_back(Triangle(3, "Back (z=-1)", v000, v100, v110));
    triangles.push_back(Triangle(4, "Back (z=-1)", v000, v110, v010));

    // Right face (x = +1)
    triangles.push_back(Triangle(5, "Right (x=+1)", v101, v100, v110));
    triangles.push_back(Triangle(6, "Right (x=+1)", v101, v110, v111));

    // Left face (x = -1)
    triangles.push_back(Triangle(7, "Left (x=-1)", v000, v001, v011));
    triangles.push_back(Triangle(8, "Left (x=-1)", v000, v011, v010));

    // Top face (y = +1)
    triangles.push_back(Triangle(9, "Top (y=+1)", v011, v111, v110));
    triangles.push_back(Triangle(10, "Top (y=+1)", v011, v110, v010));

    // Bottom face (y = -1)
    triangles.push_back(Triangle(11, "Bottom (y=-1)", v000, v100, v101));
    triangles.push_back(Triangle(12, "Bottom (y=-1)", v000, v101, v001));

    // Print table header
    cout << "\nBack-Face Culling Results\n";
    cout << "Cube: side = 2, centered at origin\n";
    cout << "Eye position E = (0, 0, 5)\n\n";

    cout << "+----------------+-----------------------------------------------+-------------+-------------+------+-----+" << endl;
    cout << "| Face (plane)   | Triangle (v0, v1, v2)                         | Normal n    | View v=E-v0 | n·v  | Y/N |" << endl;
    cout << "+----------------+-----------------------------------------------+-------------+-------------+------+-----+" << endl;

    // Process each triangle
    for (const auto& tri : triangles) {
        // Compute n = (v1 - v0) × (v2 - v0)
        Vec3 edge1 = tri.v1 - tri.v0;
        Vec3 edge2 = tri.v2 - tri.v0;
        Vec3 n = edge1.cross(edge2);

        // Compute v = E - v0
        Vec3 v = E - tri.v0;

        // Compute n · v
        double dot_product = n.dot(v);

        // Determine visibility: if n·v < 0, visible (Y), otherwise not visible (N)
        string visible = (dot_product < 0) ? "Y" : "N";

        printTableRow(tri.face, tri.v0, tri.v1, tri.v2, n, v, dot_product, visible);
    }

    cout << "+----------------+-----------------------------------------------+-------------+-------------+------+-----+" << endl;

    // Summary
    int visible_count = 0;
    int culled_count = 0;

    for (const auto& tri : triangles) {
        Vec3 edge1 = tri.v1 - tri.v0;
        Vec3 edge2 = tri.v2 - tri.v0;
        Vec3 n = edge1.cross(edge2);
        Vec3 v = E - tri.v0;
        double dot_product = n.dot(v);

        if (dot_product >= 0) {
            culled_count++;
        } else {
            visible_count++;
        }
    }

    cout << "\nSummary: " << visible_count << " visible, " << culled_count << " culled" << endl;

    return 0;
}
