# ProjectAPCG

Academic project for computer graphics course (ATGP/CG).

## Prerequisites (One-time setup per computer)

Before building the project, ensure you have the following tools installed:

### Windows

1. **Install Git** from https://git-scm.com/

2. **Install Visual Studio 2022 or newer** with:
   - "Desktop development with C++" workload
   - A Windows SDK (latest recommended)

3. **Install CMake 3.25 or newer** from https://cmake.org/download/
   - Ensure CMake is available in your PATH

4. **Install vcpkg** (one-time setup):
   ```powershell
   git clone https://github.com/microsoft/vcpkg.git "$env:USERPROFILE\vcpkg"
   cd "$env:USERPROFILE\vcpkg"
   .\bootstrap-vcpkg.bat -disableMetrics
   ```

5. **Configure VCPKG_ROOT as a persistent environment variable**:
   ```powershell
   [Environment]::SetEnvironmentVariable("VCPKG_ROOT", "$env:USERPROFILE\vcpkg", "User")
   ```

6. **Open a new terminal** to pick up the updated environment variable, then verify:
   ```powershell
   echo $env:VCPKG_ROOT
   & "$env:VCPKG_ROOT\vcpkg.exe" version
   ```

### Installing Dependencies

The project dependencies (SDL3, Box2D, GLM, GLAD) are automatically installed through vcpkg Manifest Mode during the CMake configuration step. You do **not** need to manually install any third-party libraries.

---

## Building the Project

After completing the prerequisites above, use these exact commands to build:

### Configure

```bash
cmake --preset default
```

This command:
- Uses the vcpkg toolchain to resolve all dependencies declared in `vcpkg.json`
- Creates the build directory at `build/`
- Downloads and installs SDL3, Box2D, GLM, and GLAD (with OpenGL 3.3 support)

### Build (Debug)

```bash
cmake --build --preset debug
```

This builds the Debug configuration. The executable will be at:
- Windows (Visual Studio): `build/Debug/ProjectAPCG.exe`
- Other generators: `build/` (check generator documentation)

### Build (Release)

```bash
cmake --build --preset release
```

### Build (AddressSanitizer)

```bash
cmake --preset asan
cmake --build --preset asan
```

**Note:** MSVC 14.28+ (Visual Studio 2019 16.10+) supports `/fsanitize=address`. However, the linker integration requires the MSVC Clang toolset for full functionality. The native MSVC linker may not fully support `/fsanitize:address` as a linker option. For best ASan results:

- Use Ninja with GCC/Clang or LLVM
- Use Visual Studio with Clang toolset (requires "Clang support for Windows C++" workload)
- The MSVC ASan build may produce warnings but instrumentation is applied to compiled objects

If ASan diagnostics are not being reported, ensure the runtime DLL `clang_rt.asan_dynamic-x86_64.dll` is available next to the executable.

---

## Running the Application

After building, run the executable:

```powershell
# Windows
.\build\Debug\ProjectAPCG.exe

# Release
.\build\Release\ProjectAPCG.exe
```

---

## Opening in Visual Studio

You can open the project folder in Visual Studio 2022 or newer:

1. **File → Open → Folder**
2. Navigate to the project directory
3. Visual Studio will automatically use CMake to build the project

No manually maintained solution files (`.sln`) are required.

---

## Project Structure

```
ProjectAPCG/
├── CMakeLists.txt       # Build configuration
├── CMakePresets.json    # CMake preset configurations
├── vcpkg.json           # Dependency manifest
├── README.md            # This file
├── .gitignore           # Git ignore rules
├── .github/
│   └── workflows/
│   └── build.yml       # CI/CD workflow
├── src/
│   └── main.cpp        # Application entry point
└── graphics/           # Graphics assets (if present)
```

---

## Requirements Summary

| Requirement | Version |
|-------------|---------|
| CMake | 3.25+ |
| C++ Compiler | C++17 compatible |
| Visual Studio | 2022+ (Windows) |
| Git | Any recent version |
| vcpkg | Latest |
| VCPKG_ROOT | Must be set |

---

## Dependencies

| Package | Purpose |
|---------|---------|
| SDL3 | Windowing, input, OpenGL context |
| Box2D | 2D physics engine |
| GLM | Mathematics library |
| GLAD | OpenGL function loader (gl-api-33 feature) |
| OpenGL | Graphics API (provided by OS/driver) |