# Part B1 - Custom Camera Function

## Implementation Overview

This part implements a custom camera transformation function `setCamera()` that computes the ModelView matrix from eye position, look-at point, and up vector.

## Files

- **src/camera.h** - Vec3 structure and setCamera() declaration
- **src/camera.cpp** - Implementation of setCamera() with matrix computation
- **src/main.cpp** - Demo program that calls setCamera()
- **Makefile** - Build configuration (supports macOS and Linux)

## Algorithm

The `setCamera(Vec3 eye, Vec3 look, Vec3 up)` function:

1. Computes **l** (viewing direction): `l = normalize(look - eye)`
2. Computes **r** (right vector): `r = normalize(l × up)`
3. Computes **u** (true up): `u = normalize(r × l)`
4. Constructs 4×4 ModelView matrix:
   ```
   ┌  r.x   r.y   r.z  -r·eye ┐
   │  u.x   u.y   u.z  -u·eye │
   │ -l.x  -l.y  -l.z   l·eye │
   └  0     0     0      1    ┘
   ```
5. Applies via `glLoadMatrixf()`

## Compilation

```bash
# Build the camera program
make camera

# Or build all programs
make all

# Clean build artifacts
make clean
```

## Running the Program

```bash
./camera
```

The program window will open displaying a wireframe cube and colored triangle.

### Keyboard Controls:
- **'0'** - Switch to default OpenGL camera (gluLookAt) for outputs/default.png
- **'1'** - Switch to custom setCamera() for outputs/cameraView.png
- **'Q' or ESC** - Quit

## Console Output

The program prints the ModelView matrix to the console, including:
- Input parameters (eye, look, up)
- Computed camera basis vectors (l, r, u)
- Full 4×4 ModelView matrix

This output can be compared with Part A viewing matrix calculations.

## Screenshots Required

### 1. outputs/default.png (Default View)

**Steps:**
1. Run `./camera`
2. Press **'0'** to switch to default camera
3. Take screenshot

**macOS:**
```bash
# Method 1: Keyboard shortcut
Cmd + Shift + 4, then press Spacebar, click the window

# Method 2: Command line
screencapture -w outputs/default.png
# Then click on the camera window
```

**Linux:**
```bash
# Using scrot
scrot -s outputs/default.png

# Using gnome-screenshot
gnome-screenshot -w -f outputs/default.png
```

### 2. outputs/cameraView.png (Custom Camera)

**Steps:**
1. With program still running, press **'1'** to switch to custom camera
2. Take screenshot using same method as above, save as `outputs/cameraView.png`

**Note:** Both screenshots should look identical (verifying correctness), but the console output for mode '1' will show the custom ModelView matrix computation.

## Deliverables Checklist

- [x] src/camera.h - Camera header with setCamera() declaration
- [x] src/camera.cpp - Implementation with r, u, l computation
- [x] src/main.cpp - Calls setCamera() with test parameters
- [ ] outputs/default.png - Screenshot with default camera (press '0')
- [ ] outputs/cameraView.png - Screenshot with custom camera (press '1')
- [x] Console prints ModelView matrix (automatic when running)

## Testing

The custom setCamera() should produce identical visual output to gluLookAt() when using the same parameters. You can verify this by toggling between modes '0' and '1'.

**Test parameters:**
- Eye: (4, 3, 2)
- Look: (1, 1, 1)
- Up: (0, 1, 0)

## Notes

- The warnings about deprecated OpenGL functions are expected on macOS but do not affect functionality
- The ModelView matrix is displayed in row-major format for readability
- The implementation follows standard computer graphics conventions
- Matrix comparison with Part A can verify correctness of the transformation
