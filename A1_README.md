# A1 - Viewing Transformation Matrix

## Assignment Completion Summary

All requirements for A1 have been completed successfully.

## Deliverables

### 1. Detailed Calculations Document

**Location:** `calculations/viewing_matrix_steps.md` and `calculations/viewing_matrix_steps.tex`

This document contains all the detailed numeric steps for:
- Step 1: Computing l = normalize(L - E)
- Step 2: Computing r = normalize(l × U)
- Step 3: Computing u = r × l
- Step 4: Building R and T matrices, then computing V = R × T
- Step 5: Transforming the three points P₁, P₂, P₃ to camera space
- Step 6: Verification notes about OpenGL's gluLookAt

Both exact (symbolic) and numerical (decimal) values are provided.

**Note:** A LaTeX source file (.tex) is provided. To generate the PDF:
```bash
cd calculations
pdflatex viewing_matrix_steps.tex
```

If you don't have LaTeX installed, the markdown version (.md) contains all the same information and can be viewed directly or converted to PDF using any markdown-to-PDF tool.

### 2. C++ Implementation

**Location:** `src/view_matrix.cpp`

This program:
- Computes the viewing transformation matrix V step-by-step
- Transforms the three given points to camera space
- Displays all intermediate calculations
- Prints the final viewing matrix and transformed points
- Provides verification notes comparing to OpenGL convention

**Compilation:**
```bash
make view_matrix
```

**Execution:**
```bash
./view_matrix
```

### 3. Console Output

**Location:** `outputs/console_output.txt`

The captured console output showing all calculations and results.

## Results Summary

### Viewing Matrix V:
```
[ 0.31623   0         -0.94868   0.63246   ]
[ -0.50709  0.84515   -0.16903   -0.16903  ]
[ 0.80178   0.53452    0.26726   -5.34522  ]
[ 0         0          0          1         ]
```

### Transformed Points:
- P₁' = (0.63246, -0.16903, -5.34522)
- P₂' = (-0.63246, 0.16903, -2.13809)
- P₃' = (1.89737, -1.35227, -1.60357)

## Verification

The computed viewing matrix matches the OpenGL convention for `gluLookAt(4, 3, 2, 1, 1, 1, 0, 1, 0)`:
- Uses column-major storage (OpenGL standard)
- Implements right-handed coordinate system
- Camera looks down negative Z-axis in camera space

## Files Structure

```
A2_Package/
├── calculations/
│   ├── viewing_matrix_steps.tex   # LaTeX source with all calculations
│   └── viewing_matrix_steps.md    # Markdown version with all calculations
├── src/
│   └── view_matrix.cpp            # C++ implementation
├── outputs/
│   └── console_output.txt         # Captured program output
├── Makefile                       # Build configuration
└── A1_README.md                   # This file
```
