# Python Environment Guide

## Virtual Environment vs System Python

### ❌ System Python (Not Recommended)
```bash
# Installing directly to system
sudo pip install package  # DON'T DO THIS
```

**Problems:**
- Can break system tools that depend on Python
- Conflicts between projects with different dependency versions
- Requires sudo/admin rights
- Hard to reproduce on other machines
- Can't easily clean up or reset

### ✅ Virtual Environment (Recommended)
```bash
# Each project has its own isolated environment
python -m venv venv
source venv/bin/activate  # or venv\Scripts\activate.bat on Windows
pip install package
```

**Benefits:**
- ✅ Complete isolation - won't affect system or other projects
- ✅ No admin/sudo needed
- ✅ Reproducible - `requirements.txt` ensures same versions
- ✅ Easy cleanup - just delete `venv/` folder
- ✅ Different projects can use different Python/package versions

## How It Works in This Project

### 1. Virtual Environment Location
```
project/
├── venv/                 # Virtual environment (git-ignored)
│   ├── bin/             # Python executable and scripts (Unix)
│   ├── Scripts/         # Python executable and scripts (Windows)
│   ├── lib/             # Installed packages
│   └── pyvenv.cfg       # Configuration
├── src/                 # Your C++ code
├── python/              # Python bindings
└── requirements.txt     # Python dependencies
```

### 2. CMake Integration
When you activate the venv, CMake automatically finds the venv's Python:
```bash
source venv/bin/activate  # Activate first
cmake ..                  # CMake uses venv Python
```

CMake will:
- Use `venv/bin/python` instead of system Python
- Link against venv's Python headers
- Build `mathlib_py` module into venv's site-packages

### 3. IDE Integration

**VS Code:**
- Automatically detects `venv/` in project root
- Uses venv for IntelliSense, linting, debugging
- Test Explorer uses venv Python
- Terminal auto-activates venv (if configured)

**Visual Studio 2022:**
- Add Python environment: Tools → Python → Python Environments
- Select the venv from the list
- Set as default for the project

### 4. Test Discovery
With venv active:
- **Python tests**: Use venv's unittest/pytest
- **C++ tests**: Unaffected (GTest is C++)
- Both show in Test Explorer

## Workflow

### Initial Setup (Once)
```bash
# Create and activate venv
python -m venv venv
source venv/bin/activate  # Linux/macOS
# or
venv\Scripts\activate.bat  # Windows

# Install dependencies
pip install -r requirements.txt
```

### Daily Development
```bash
# 1. Activate venv
source venv/bin/activate

# 2. Build project
mkdir build && cd build
cmake ..
cmake --build .

# 3. Run tests
python ../python/test_bindings.py
```

### Deactivate When Done
```bash
deactivate  # Returns to system Python
```

## Common Scenarios

### Adding a New Python Dependency
```bash
# With venv active
pip install numpy scipy pandas
pip freeze > requirements.txt  # Save for others
```

### Sharing with Team
```bash
# Commit requirements.txt (NOT venv/)
git add requirements.txt
git commit -m "Add numpy dependency"

# Team member setup:
python -m venv venv
source venv/bin/activate
pip install -r requirements.txt  # Gets exact versions
```

### Multiple Python Versions
```bash
# Python 3.9 project
python3.9 -m venv venv39

# Python 3.11 project
python3.11 -m venv venv311

# Each project isolated!
```

### CI/CD Integration
```yaml
# .github/workflows/test.yml
steps:
  - uses: actions/setup-python@v4
    with:
      python-version: '3.11'
  - run: python -m venv venv
  - run: source venv/bin/activate
  - run: pip install -r requirements.txt
  - run: cmake -S . -B build
  - run: cmake --build build
  - run: python python/test_bindings.py
```

## Troubleshooting

### "Module not found" when running tests
```bash
# Make sure venv is activated
which python  # Should show venv/bin/python
# or
where python  # Windows

# If not activated:
source venv/bin/activate
```

### CMake finds wrong Python
```bash
# Activate venv BEFORE running cmake
source venv/bin/activate
rm -rf build  # Clean build directory
cmake -S . -B build  # Reconfigure
```

### VS Code not using venv
1. Open Command Palette (Ctrl+Shift+P)
2. "Python: Select Interpreter"
3. Choose `./venv/bin/python`

### Rebuilding venv from scratch
```bash
# Delete and recreate
rm -rf venv
python -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

## Best Practices Summary

1. ✅ **Always use venv** for Python projects
2. ✅ **Activate before building** (so CMake finds it)
3. ✅ **Add venv/ to .gitignore** (already done)
4. ✅ **Commit requirements.txt** (for reproducibility)
5. ✅ **Document Python version** in README
6. ✅ **Use setup scripts** (setup.sh/setup.bat) for easy onboarding

## Alternative: Conda

If you prefer Conda:
```bash
conda create -n mathlib python=3.11
conda activate mathlib
pip install -r requirements.txt
```

Works the same way! CMake will find Conda's Python when activated.

---

**Bottom Line:** Virtual environments are the industry standard for Python development. This project is configured to work seamlessly with venv, giving you isolation, reproducibility, and a professional workflow.
