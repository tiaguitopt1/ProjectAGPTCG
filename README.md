# ProjectPTCG

ProjectPTCG is a C++20 game engine developed using CMake and vcpkg. It currently includes two games: **Shooter** and **Platformer**.

## Requirements

- Git
- CMake 3.25 or newer
- A C++20-compatible compiler
- [vcpkg](https://github.com/microsoft/vcpkg), with the `VCPKG_ROOT` environment variable configured

Project dependencies are managed and installed automatically by vcpkg during CMake configuration.

## Build

Clone the repository and build the project:

```bash
git clone https://github.com/tiaguitopt1/ProjectAGPTCG.git
cmake --preset default
cmake --build --preset debug
```
