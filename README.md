# Assignment 2 - Computer Graphics

## Folder Structure

```
A2_Package/
├── src/
│   ├── view_matrix.cpp 
│   ├── backface.cpp 
│   ├── camera.h, camera.cpp  
│   ├── painter.h, painter.cp
│   ├── zbuffer.h, zbuffer.cpp 
│   └── main.cpp 
├── outputs/
│   ├── default.png 
│   ├── cameraView.png
│   ├── painter_correct.png
│   ├── painter_fail.png
│   ├── zbuffer_color.png
│   └── zbuffer_depth.png
├── calculations/
│   └── backface_table.pdf 
│   └── viewing_matrix_steps.pdf 
├── Makefile
└── README.md
```

## Build & Run

### Compilation (Works on both macOS and Linux)

```bash
# Build all programs
make all
```

### Running the Programs

#### Part A1 - View Matrix
```bash
./view_matrix
# Outputs view matrix to console
```

#### Part A2 - Back-Face Culling
```bash
./backface
# Outputs table to console
```

#### Part B1, B2, B3 - Interactive Demo
```bash
./camera
```

**Keyboard Controls:**
- **'0'** - Default camera (gluLookAt) → Screenshot for `outputs/default.png`
- **'1'** - Custom setCamera() → Screenshot for `outputs/cameraView.png`
- **'2'** - Painter correct → Screenshot for `outputs/painter_correct.png`
- **'3'** - Painter fail → Screenshot for `outputs/painter_fail.png`
- **'4'** - Z-buffer demo → Generates PPM/PGM files
- **'Q'** or **ESC** - Quit

## Platform-Specific Notes

### Linux Lab Machines
- Uses OpenGL/GLUT libraries: `-lGL -lGLU -lglut`
- Automatically detected by Makefile
- All programs tested and working

### macOS
- Uses Frameworks: `-framework OpenGL -framework GLUT`
- Headers: `<GLUT/glut.h>` instead of `<GL/glut.h>`
- Automatically handled by preprocessor directives

## Implementation Summary

### Part A1 - View Matrix (10 marks)
- **Input:** Eye(1,2,3), Look(4,5,6), Up(7,8,9)
- **Output:** Computed 4×4 view matrix printed to console
- **Algorithm:** Gram-Schmidt orthonormalization

### Part A2 - Back-Face Culling (20 marks)
- **Input:** Cube centered at origin (side=2), Eye(0,0,5)
- **Output:** Table with 12 triangles, normals, view vectors, dot products
- **Algorithm:** n·v test (cull if ≥ 0)
- **Result:** 10 visible, 2 culled

### Part B1 - Custom Camera (15 marks)
- **Function:** `setCamera(Vec3 eye, Vec3 look, Vec3 up)`
- **Algorithm:**
  1. Compute l = normalize(look - eye)
  2. Compute r = normalize(l × up)
  3. Compute u = normalize(r × l)
  4. Construct 4×4 ModelView matrix
  5. Apply via `glLoadMatrixf()`
- **Verification:** Custom camera produces identical result to `gluLookAt()`

### Part B2 - Painter's Algorithm (15 marks)
- **Algorithm:** Sort by average z-depth, draw back-to-front
- **Correct case:** 3 non-intersecting triangles (z = -5, -6, -7)
- **Failure case:** Intersecting triangles with visible artifacts
- **Lesson:** Painter's algorithm fails for intersecting polygons

### Part B3 - Software Z-Buffer (30 marks)
- **Resolution:** 256×256 pixels
- **Buffers:** Z[256][256] (depth), Frame[256][256] (color)
- **Algorithm:** Barycentric rasterization with per-pixel depth test
- **Features:**
  - Initialize Z to 255 (far)
  - For each pixel: if z < Z[y][x], update Z and color
  - Export PPM (color) and PGM (depth)
- **Advantage:** Correctly handles overlapping/intersecting polygons

## Dependencies

- C++ compiler (g++)
- OpenGL/GLUT libraries
- ImageMagick (for PPM/PGM → PNG conversion)