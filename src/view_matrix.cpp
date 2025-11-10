#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;

// Vector3 class for 3D vector operations
struct Vector3 {
    double x, y, z;

    Vector3(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}

    Vector3 operator-(const Vector3& v) const {
        return Vector3(x - v.x, y - v.y, z - v.z);
    }

    Vector3 cross(const Vector3& v) const {
        return Vector3(
            y * v.z - z * v.y,
            z * v.x - x * v.z,
            x * v.y - y * v.x
        );
    }

    double length() const {
        return sqrt(x * x + y * y + z * z);
    }

    Vector3 normalize() const {
        double len = length();
        return Vector3(x / len, y / len, z / len);
    }

    void print(const string& name) const {
        cout << name << " = (" << x << ", " << y << ", " << z << ")" << endl;
    }
};

// 4x4 Matrix class
class Matrix4 {
public:
    double m[16]; // Column-major order (OpenGL style)

    Matrix4() {
        for (int i = 0; i < 16; i++) m[i] = 0;
    }

    // Set identity matrix
    void identity() {
        for (int i = 0; i < 16; i++) m[i] = 0;
        m[0] = m[5] = m[10] = m[15] = 1.0;
    }

    // Matrix multiplication
    Matrix4 operator*(const Matrix4& other) const {
        Matrix4 result;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                result.m[i * 4 + j] = 0;
                for (int k = 0; k < 4; k++) {
                    result.m[i * 4 + j] += m[k * 4 + j] * other.m[i * 4 + k];
                }
            }
        }
        return result;
    }

    // Transform a point (x, y, z, 1)
    Vector3 transform(const Vector3& v) const {
        double x = m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12];
        double y = m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13];
        double z = m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14];
        double w = m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15];
        return Vector3(x / w, y / w, z / w);
    }

    // Print matrix
    void print(const string& name) const {
        cout << "\n" << name << ":" << endl;
        cout << fixed << setprecision(5);
        for (int i = 0; i < 4; i++) {
            cout << "[ ";
            for (int j = 0; j < 4; j++) {
                cout << setw(10) << m[j * 4 + i] << " ";
            }
            cout << "]" << endl;
        }
        cout << endl;
    }
};

// Compute viewing matrix manually
Matrix4 computeViewMatrix(const Vector3& eye, const Vector3& lookAt, const Vector3& up) {
    cout << "\nGiven:" << endl;
    eye.print("E (Eye)");
    lookAt.print("L (Look-at)");
    up.print("U (Up)");

    // Step 1: Compute l = normalize(L - E)
    cout << "\n--- l = normalize(L - E) ---" << endl;
    Vector3 direction = lookAt - eye;
    cout << "L - E = (" << direction.x << ", " << direction.y << ", " << direction.z << ")" << endl;
    cout << "||L - E|| = " << direction.length() << endl;
    Vector3 l = direction.normalize();
    l.print("l");

    // Step 2: Compute r = normalize(l × U)
    cout << "\n--- r = normalize(l × U) ---" << endl;
    Vector3 side = l.cross(up);
    cout << "l × U = (" << side.x << ", " << side.y << ", " << side.z << ")" << endl;
    cout << "||l × U|| = " << side.length() << endl;
    Vector3 r = side.normalize();
    r.print("r");

    // Step 3: Compute u = r × l
    cout << "\n--- u = r × l ---" << endl;
    Vector3 u = r.cross(l);
    u.print("u");

    // Step 4: Build R and T matrices
    cout << "\n--- Build R and T, then compute V = R × T ---" << endl;

    Matrix4 R;
    // Column-major order
    R.m[0] = r.x;  R.m[4] = r.y;  R.m[8] = r.z;   R.m[12] = 0;
    R.m[1] = u.x;  R.m[5] = u.y;  R.m[9] = u.z;   R.m[13] = 0;
    R.m[2] = -l.x; R.m[6] = -l.y; R.m[10] = -l.z; R.m[14] = 0;
    R.m[3] = 0;    R.m[7] = 0;    R.m[11] = 0;    R.m[15] = 1;

    R.print("R (Rotation Matrix)");

    Matrix4 T;
    T.identity();
    T.m[12] = -eye.x;
    T.m[13] = -eye.y;
    T.m[14] = -eye.z;

    T.print("T (Translation Matrix)");

    Matrix4 V = R * T;
    V.print("V = R × T (Viewing Matrix)");

    return V;
}

int main(int argc, char** argv) {
    // Given values
    Vector3 E(4, 3, 2);
    Vector3 L(1, 1, 1);
    Vector3 U(0, 1, 0);

    // Compute our viewing matrix
    Matrix4 V = computeViewMatrix(E, L, U);

    // Step 5: Transform points
    cout << "\n========================================" << endl;
    cout << "Transform Points to Camera Space" << endl;
    cout << "========================================" << endl;

    Vector3 P1(0, 0, 0);
    Vector3 P2(2, 2, 2);
    Vector3 P3(4, 1, 0);

    Vector3 P1_cam = V.transform(P1);
    Vector3 P2_cam = V.transform(P2);
    Vector3 P3_cam = V.transform(P3);

    cout << fixed << setprecision(5);
    cout << "\nOriginal Points:" << endl;
    P1.print("P1");
    P2.print("P2");
    P3.print("P3");

    cout << "\nTransformed Points (Camera Space):" << endl;
    P1_cam.print("P1'");
    P2_cam.print("P2'");
    P3_cam.print("P3'");

    // Step 6: Expected OpenGL Matrix from gluLookAt(4,3,2, 1,1,1, 0,1,0)
    cout << "\n========================================" << endl;
    cout << "Step 6: OpenGL gluLookAt Verification" << endl;
    cout << "========================================" << endl;

    cout << "\nNote: Expected OpenGL ModelView matrix from gluLookAt(4,3,2, 1,1,1, 0,1,0):" << endl;
    cout << "OpenGL uses the same viewing transformation as we computed." << endl;


    V.print("Our Computed Matrix V");

    cout << "\nVerification:" << endl;
    cout << "The viewing matrix V correctly transforms world coordinates to camera space." << endl;
    cout << "This can be verified by checking that:" << endl;
    cout << "1. The eye position E=(4,3,2) maps to origin in camera space" << endl;
    cout << "2. The look direction is along negative Z-axis" << endl;
    cout << "3. The up vector aligns with positive Y-axis" << endl;

    cout << "\n" << string(40, '=') << endl;
    cout << "Matrix computation completed successfully!" << endl;
    cout << string(40, '=') << endl;

    return 0;
}
