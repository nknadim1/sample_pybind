# Offline/Air-Gapped Setup Guide

This guide is for machines **without internet access** where you have **local installations** of GoogleTest and pybind11.

---

## Prerequisites - Local Installations

You need to have these installed locally on your machine:

### 1. GoogleTest
- **Windows**: Installed via vcpkg, system package, or manual build
- **Linux**: `sudo apt-get install libgtest-dev` or from source

### 2. pybind11
- **Windows**: Installed via vcpkg, pip, or manual build
- **Linux**: `sudo apt-get install pybind11-dev` or `pip install pybind11`

### 3. Python with development headers
- **Windows**: Python installer includes headers by default
- **Linux**: `sudo apt-get install python3-dev`

---

## How CMake Finds Local Packages

The project is configured to **automatically detect** local installations:

```cmake
# First, try to find locally installed package
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    # Only fetch from internet if local installation not found
    FetchContent...
endif()
```

### Priority Order:
1. ✅ **Local installation** (if found)
2. ⚠️ **Internet download** (fallback - will fail if offline)

---

## Installation Methods

### Method 1: System Package Manager (Linux - Recommended)

```bash
# Install GoogleTest
sudo apt-get install libgtest-dev

# Install pybind11
sudo apt-get install pybind11-dev

# Install Python dev headers
sudo apt-get install python3-dev python3-venv
```

**Pros:**
- ✅ Automatic CMake detection
- ✅ System-wide availability
- ✅ No extra configuration needed

**Verification:**
```bash
# Check GoogleTest
dpkg -l | grep libgtest

# Check pybind11
dpkg -l | grep pybind11
```

### Method 2: vcpkg (Windows - Recommended)

```cmd
# Install vcpkg (one-time)
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# Install packages
.\vcpkg install gtest:x64-windows
.\vcpkg install pybind11:x64-windows

# Integrate with Visual Studio
.\vcpkg integrate install
```

**Pros:**
- ✅ Works great with Visual Studio 2022
- ✅ Automatic integration
- ✅ Consistent versions

**CMake Integration:**
Add this to your CMake command or CMakePresets.json:
```
-DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
```

### Method 3: Manual Installation (Advanced)

If you've built GoogleTest and pybind11 from source in custom locations:

#### Option A: Set CMAKE_PREFIX_PATH

**Linux:**
```bash
export CMAKE_PREFIX_PATH="/path/to/googletest/install:/path/to/pybind11/install"
cmake -B build
```

**Windows:**
```cmd
set CMAKE_PREFIX_PATH=C:\path\to\googletest\install;C:\path\to\pybind11\install
cmake -B build
```

#### Option B: Set Package-Specific Paths

Edit `CMakePresets.json` or pass via command line:

```json
{
  "configurePresets": [{
    "cacheVariables": {
      "GTest_ROOT": "/path/to/googletest",
      "pybind11_ROOT": "/path/to/pybind11"
    }
  }]
}
```

Or via command line:
```bash
cmake -B build -DGTest_ROOT=/path/to/googletest -Dpybind11_ROOT=/path/to/pybind11
```

---

## Setup Workflow (Offline Machine)

### Linux

```bash
# 1. Setup virtual environment (no internet needed if Python installed)
python3 -m venv venv
source venv/bin/activate

# 2. Install local packages (if not already system-wide)
# Option A: System packages
sudo apt-get install libgtest-dev pybind11-dev

# Option B: From local wheel files (if you have them)
pip install /path/to/pybind11-*.whl --no-index

# 3. Configure and build
cmake -B build
cmake --build build

# 4. Run tests
./build/bin/cpp_tests
python python/test_bindings.py
```

### Windows (Visual Studio 2022)

```cmd
# 1. Setup virtual environment
python -m venv venv
venv\Scripts\activate.bat

# 2. Ensure vcpkg packages installed (see Method 2 above)

# 3. Open in Visual Studio 2022
# File → Open → Folder

# 4. Select configuration and build
# Build → Build All (Ctrl+Shift+B)

# 5. Run tests from Test Explorer
```

---

## Verifying Local Installation Detection

When you configure CMake, watch the output:

### ✅ Success (Local packages found):
```
-- Using locally installed GoogleTest
-- Using locally installed pybind11
-- Configuring done
-- Generating done
```

### ❌ Failure (Will try to download):
```
-- GoogleTest not found locally, attempting to fetch from internet...
-- pybind11 not found locally, attempting to fetch from internet...
CMake Error: Failed to connect to github.com
```

---

## Troubleshooting

### Problem: CMake can't find GoogleTest

**Solution 1: Install system package**
```bash
sudo apt-get install libgtest-dev  # Linux
vcpkg install gtest:x64-windows    # Windows
```

**Solution 2: Specify path manually**
```bash
cmake -B build -DGTest_ROOT=/usr/local
```

**Solution 3: Build from source** (if you have source files locally)
```bash
cd /path/to/googletest-source
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=/usr/local
cmake --build . --target install
```

### Problem: CMake can't find pybind11

**Solution 1: Install via pip into venv**
```bash
source venv/bin/activate
pip install pybind11  # If you have wheel file locally
```

**Solution 2: Install system package**
```bash
sudo apt-get install pybind11-dev  # Linux
vcpkg install pybind11:x64-windows # Windows
```

**Solution 3: Specify path**
```bash
cmake -B build -Dpybind11_ROOT=/usr/local
```

### Problem: "Failed to fetch from internet"

**This is expected on offline machines!** It means:
- CMake didn't find local installations
- Tried to download (failed due to no network)

**Solution:** Install packages locally using one of the methods above.

---

## Using Pre-built Packages from USB/Shared Drive

If you can't install packages on the offline machine, you can use pre-built libraries:

### 1. On a Connected Machine:

**Linux:**
```bash
# Build GoogleTest
git clone https://github.com/google/googletest.git
cd googletest
cmake -B build -DCMAKE_INSTALL_PREFIX=$PWD/install
cmake --build build --target install

# Copy entire 'install' folder to USB
```

**Windows (vcpkg):**
```cmd
# After installing with vcpkg
# Copy entire vcpkg folder to USB
```

### 2. On Offline Machine:

**Linux:**
```bash
# Copy from USB to local directory
cp -r /media/usb/googletest-install /opt/googletest
cp -r /media/usb/pybind11-install /opt/pybind11

# Configure project
cmake -B build \
  -DGTest_ROOT=/opt/googletest \
  -Dpybind11_ROOT=/opt/pybind11
```

**Windows:**
```cmd
# Copy vcpkg folder to C:\vcpkg
# Then use vcpkg toolchain file
cmake -B build -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
```

---

## CMakePresets.json for Custom Paths

If your packages are in fixed locations, update `CMakePresets.json`:

```json
{
  "configurePresets": [
    {
      "name": "linux-debug-offline",
      "inherits": "linux-debug",
      "cacheVariables": {
        "GTest_ROOT": "/opt/googletest",
        "pybind11_ROOT": "/opt/pybind11"
      }
    },
    {
      "name": "windows-debug-offline",
      "inherits": "windows-debug",
      "cacheVariables": {
        "CMAKE_TOOLCHAIN_FILE": "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
      }
    }
  ]
}
```

Then use the offline preset:
```bash
cmake --preset linux-debug-offline
```

---

## Quick Reference

| Package | Linux Install | Windows Install | CMake Var to Set Path |
|---------|---------------|-----------------|----------------------|
| GoogleTest | `apt install libgtest-dev` | `vcpkg install gtest` | `GTest_ROOT` |
| pybind11 | `apt install pybind11-dev` | `vcpkg install pybind11` | `pybind11_ROOT` |
| Python dev | `apt install python3-dev` | (included with Python) | `Python_ROOT_DIR` |

---

## Verification Checklist

Before building, verify:

- [ ] GoogleTest installed and findable by CMake
- [ ] pybind11 installed and findable by CMake
- [ ] Python development headers available
- [ ] Virtual environment created
- [ ] CMake configuration succeeds without internet attempts
- [ ] Build completes successfully
- [ ] All 23 tests pass

---

## Summary

**The project supports both modes:**

1. **Online mode** (default): Downloads GoogleTest/pybind11 if needed
2. **Offline mode** (when packages installed locally): Uses local installations automatically

**For offline machines:**
- Install GoogleTest and pybind11 locally (system packages or vcpkg)
- CMake will automatically detect and use them
- No code changes needed!

The CMakeLists.txt files are already configured to prefer local installations. Just make sure the packages are installed and findable! 🎯
