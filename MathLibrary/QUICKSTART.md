# Quick Start Guide

## 🚀 IDE Workflow (Recommended)

### Windows - Visual Studio 2022

**Step 1: Setup (one-time)**
```cmd
setup.bat
```

**Step 2: Open & Build**
1. File → Open → Folder
2. Build → Build All (Ctrl+Shift+B)
3. Test → Test Explorer → Run All ▶️

**Done!** ✅ 23 tests passing

---

### Linux - VS Code / code-oss

**Step 1: Setup (one-time)**
```bash
./setup.sh
```

**Step 2: Open & Build**
1. File → Open Folder
2. Select Python interpreter (venv/bin/python)
3. Select CMake kit (GCC)
4. Press F7 to build
5. Test Explorer (flask icon) → Run All ▶️

**Done!** ✅ 23 tests passing

---

## 📖 Need More Details?

See [IDE_WORKFLOW.md](IDE_WORKFLOW.md) for complete step-by-step guides.

---

## 🔧 Command Line Alternative (Optional)

**Linux:**
```bash
./setup.sh
mkdir build && cd build
cmake .. && cmake --build .
./bin/cpp_tests  # C++ tests
cd .. && python python/test_bindings.py  # Python tests
```

**Windows:**
```cmd
setup.bat
mkdir build && cd build
cmake .. && cmake --build . --config Release
bin\Release\cpp_tests.exe
cd .. && python python\test_bindings.py
```

---

## 📁 What You Got## 📁 What You Got

- **C++ Library**: `src/calculator.{h,cpp}` - Core logic
- **Python Bindings**: `python/bindings.cpp` - Exposes C++ to Python
- **C++ Tests**: `tests/test_calculator.cpp` - GTest suite (12 tests)
- **Python Tests**: `python/test_bindings.py` - Binding tests (11 tests)
- **Cross-platform**: Works on Windows (VS 2022) & Linux (code-oss)
- **Virtual environment**: Isolated Python dependencies

---

## 💡 Tips

- **Adding C++ tests**: Edit `tests/test_calculator.cpp`, use `TEST_F` macro
- **Adding Python tests**: Edit `python/test_bindings.py`, methods start with `test_`
- **Rebuilding**: Just click Build in your IDE - tests auto-update!
- **Both test suites** show in Test Explorer together

That's it! You now have a fully functional cross-platform C++ project with Python bindings and integrated testing. 🎉
