## Build Instructions

### Prerequisites

- Visual Studio 2026
- Desktop development with C++ workload
- CMake 4.2 or later
- Git

### Configure the Project

Open a terminal in the project's root directory and run:

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
```

CMake automatically downloads and configures the required dependencies, including:

- **raylib** – Graphics and GUI
- **nlohmann/json** – JSON scene parsing

### Build the Project

**Release Build:**

```powershell
cmake --build build --config Release
```

**Debug Build:**

```powershell
cmake --build build --config Debug
```

### Run the Application

```powershell
.\build\src\Release\RayTracer.exe
```

### Open in Visual Studio

```powershell
start .\build\RayTracer.sln
```

### Clean Build

To remove previous build files and configure from scratch:

```powershell
Remove-Item -Recurse -Force build
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release
```

**Note:** The initial configuration may take longer because CMake downloads the project dependencies using FetchContent.
