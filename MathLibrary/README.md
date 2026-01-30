# MathLibrary - C++ with Python Bindings

A cross-platform C++ library with Python bindings using pybind11, complete with GTest and Python unittest integration for both Visual Studio 2022 and VS Code.

## Project Structure

```
.
├── CMakeLists.txt           # Root CMake configuration
├── src/                     # C++ source code
│   ├── calculator.h
│   ├── calculator.cpp
│   └── CMakeLists.txt
├── tests/                   # C++ GTest tests
│   ├── test_calculator.cpp
│   └── CMakeLists.txt
├── python/                  # Python bindings and tests
│   ├── bindings.cpp
│   ├── test_bindings.py
│   └── CMakeLists.txt
└── .vscode/                 # VS Code configuration
    ├── settings.json
    └── extensions.json
```

## Prerequisites

> **Note:** For offline/air-gapped machines, see [OFFLINE_SETUP.md](OFFLINE_SETUP.md) for using local installations.

### Windows (Visual Studio 2022)
- Visual Studio 2022 with C++ development tools
- Python 3.8+ with development headers
- CMake 3.15+ (included with VS 2022)

### Linux (VS Code / code-oss)
- GCC 7+ or Clang 5+
- Python 3.8+ with dev headers: `sudo apt-get install python3-dev python3-venv`
- CMake 3.15+: `sudo apt-get install cmake`
- VS Code with recommended extensions (see `.vscode/extensions.json`)

## Initial Setup

### **Step 0: Create Virtual Environment (Recommended)**

**Linux/macOS:**
```bash
chmod +x setup.sh
./setup.sh
```

**Windows:**
```cmd
setup.bat
```

**Or manually:**
```bash
# Linux/macOS
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt

# Windows
python -m venv venv
venv\Scripts\activate.bat
pip install -r requirements.txt
```

The virtual environment:
- ✅ Isolates project dependencies
- ✅ Won't affect your system Python
- ✅ Ensures reproducible builds
- ✅ Automatically detected by VS Code

**Important:** Always activate the virtual environment before building:
- Linux/macOS: `source venv/bin/activate`
- Windows: `venv\Scripts\activate.bat`

## Building the Project

> **Note:** This project is designed to be opened directly in your IDE. Command-line builds are optional!
> 
> **Offline machines:** The project automatically uses locally-installed GoogleTest and pybind11 if available. See [OFFLINE_SETUP.md](OFFLINE_SETUP.md).

### 🪟 Visual Studio 2022 (Windows) - **Recommended for Windows**

1. **One-time setup:**
   - Run `setup.bat` to create virtual environment
   
2. **Open and build:**
   - File → Open → Folder → Select project root
   - Build → Build All (Ctrl+Shift+B)
   - Test → Test Explorer → Run All

See [IDE_WORKFLOW.md](IDE_WORKFLOW.md) for detailed Visual Studio 2022 guide.

### 🐧 VS Code / code-oss (Linux) - **Recommended for Linux**

1. **One-time setup:**
   - Run `./setup.sh` to create virtual environment
   - Install recommended extensions when prompted
   
2. **Open and build:**
   - File → Open Folder → Select project root
   - Select Python interpreter: `./venv/bin/python`
   - Select CMake kit (e.g., GCC)
   - Click "Build" in status bar or press F7
   - Open Test Explorer (flask icon) → Run All

See [IDE_WORKFLOW.md](IDE_WORKFLOW.md) for detailed VS Code guide.

### ⚙️ Configuration Files

The project includes modern CMake configuration:
- **`CMakePresets.json`** - Official CMake presets (works with VS 2022, VS Code, and command line)
- **`.vscode/settings.json`** - VS Code workspace settings (auto-detects venv, enables test discovery)

Both IDEs will automatically:
- Find your virtual environment in `venv/`
- Configure CMake with correct Python paths
- Discover C++ and Python tests
- Show all tests in Test Explorer

### Option 3: Command Line (Optional)

### Option 3: Command Line (Optional)

> Most users should use the IDE workflows above. Command line is for CI/CD or advanced use cases.

#### Linux:
```bash
# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
cmake --build .

# Run C++ tests
./bin/cpp_tests

# Run Python tests (from project root)
cd ..
python3 python/test_bindings.py
```

#### Windows (Command Prompt):
```cmd
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build . --config Release

# Run C++ tests
bin\Release\cpp_tests.exe

# Run Python tests (from project root)
cd ..
python python\test_bindings.py
```

## Test Explorer Integration

### Visual Studio 2022
- **C++ Tests**: Automatically discovered via GTest adapter
  - Navigate to Test → Test Explorer
  - Tests appear under "cpp_tests" hierarchy
  
- **Python Tests**: 
  - Ensure Python development tools are installed in VS
  - Tests appear in Test Explorer with Python icon
  - Can run individually or all at once

### VS Code
- **C++ Tests**: Discovered via CMake Test Explorer
  - Shows test names from GTest
  - Results displayed with pass/fail icons
  
- **Python Tests**: Discovered via Python Test Adapter
  - Configure in `.vscode/settings.json`
  - Uses unittest discovery
  - Integrated with C++ tests in same explorer

## Troubleshooting

### Python module not found
If Python tests fail with import error:
- **Linux**: Check `build/lib/mathlib_py*.so` exists
- **Windows**: Check `build/lib/Release/mathlib_py*.pyd` exists
- Rebuild the project to regenerate bindings

### CMake can't find Python
Add Python to your PATH or specify manually:
```bash
cmake -DPython_ROOT_DIR=/path/to/python ..
```

### GTest not downloading
Check internet connection. GTest is fetched from GitHub during configuration.

### Tests not appearing in VS Code
1. Ensure CMake configuration succeeded
2. Reload window: `Ctrl+Shift+P` → "Developer: Reload Window"
3. Check CMake output for errors

## Adding New Tests

### C++ (GTest):
Add new test cases to `tests/test_calculator.cpp`:
```cpp
TEST_F(CalculatorTest, MyNewTest) {
    EXPECT_EQ(calc.add(1, 1), 2);
}
```

### Python (unittest):
Add new test methods to `python/test_bindings.py`:
```python
def test_my_new_feature(self):
    result = self.calc.add(1, 1)
    self.assertEqual(result, 2)
```

Both will automatically appear in Test Explorer after rebuild!

## License

MIT License - feel free to use this as a template for your own projects.
