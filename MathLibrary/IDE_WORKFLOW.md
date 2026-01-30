# IDE Workflow Guide - No Command Line Required!

This guide covers opening and building the project **directly in Visual Studio 2022 and VS Code** without using command line CMake.

---

## 🪟 Visual Studio 2022 Professional (Windows)

### First-Time Setup

#### Step 1: Create Virtual Environment
**Option A: Using VS 2022 Terminal**
1. Open Visual Studio 2022
2. View → Terminal (or Ctrl+`)
3. Run:
   ```cmd
   setup.bat
   ```

**Option B: PowerShell/CMD**
1. Open PowerShell in project folder
2. Run:
   ```cmd
   setup.bat
   ```

#### Step 2: Open Project in VS 2022
1. **File → Open → Folder...**
2. Select the project root folder
3. VS 2022 will automatically detect `CMakeLists.txt`
4. Wait for CMake configuration to complete (watch the Output window)

#### Step 3: Select Configuration
1. Look at the toolbar - you'll see a configuration dropdown
2. Select **x64-Debug** or **x64-Release**
3. The preset from `CMakeSettings.json` will be used automatically

#### Step 4: Build
1. **Build → Build All** (or press **Ctrl+Shift+B**)
2. Or right-click `CMakeLists.txt` in Solution Explorer → **Build**
3. Watch the Output window for build progress

### Running Tests in Visual Studio 2022

#### C++ Tests (GTest)
1. **Test → Test Explorer** (or Ctrl+E, T)
2. Wait for test discovery
3. You'll see all GTest tests listed
4. Click **Run All** ▶️ (green play button)
5. See results in real-time with ✅/❌ indicators

#### Python Tests
1. In **Test Explorer**, look for Python tests
2. Make sure Python environment is configured:
   - **Tools → Python → Python Environments**
   - Add the `venv` folder from your project
   - Set it as default
3. Python tests will appear alongside C++ tests
4. Run them the same way!

### Daily Workflow (After Setup)

```
1. Open folder in VS 2022 (File → Open → Folder)
2. Select configuration (x64-Debug/x64-Release)
3. Build → Build All (Ctrl+Shift+B)
4. Test → Test Explorer → Run All
```

**That's it!** No command line needed.

### Troubleshooting VS 2022

**Problem: CMake can't find Python**
- Solution: Make sure `venv` folder exists
- Check `CMakeSettings.json` has correct `Python_ROOT_DIR`
- Delete `build` folder and reconfigure

**Problem: Python tests not appearing**
- Solution: 
  - Tools → Python → Python Environments
  - Add Custom Environment → Browse to `venv\Scripts\python.exe`
  - Set as default for project

**Problem: Need to reconfigure CMake**
- Right-click `CMakeLists.txt` → **Delete Cache and Reconfigure**

---

## 🐧 VS Code / code-oss (Linux)

### First-Time Setup

#### Step 1: Create Virtual Environment
1. Open terminal in project folder (Ctrl+`)
2. Run:
   ```bash
   ./setup.sh
   ```
3. Virtual environment created in `venv/`

#### Step 2: Open Project in VS Code
1. **File → Open Folder...**
2. Select the project root folder
3. VS Code will prompt to install recommended extensions:
   - **C/C++** (Microsoft)
   - **CMake Tools** (Microsoft)
   - **Python** (Microsoft)
4. Click **Install All**

#### Step 3: Select Python Interpreter
A popup will appear asking to select Python interpreter:
1. Choose `./venv/bin/python`
2. Or manually:
   - **Ctrl+Shift+P** → "Python: Select Interpreter"
   - Pick the one from `venv/bin/python`

#### Step 4: Configure CMake
1. **Ctrl+Shift+P** → "CMake: Select a Kit"
2. Choose **GCC** (or your preferred compiler)
3. CMake will auto-configure (watch bottom status bar)
4. Select build variant:
   - **Ctrl+Shift+P** → "CMake: Select Variant"
   - Choose **Debug** or **Release**

#### Step 5: Build
1. Click **Build** button in status bar (bottom)
2. Or **Ctrl+Shift+P** → "CMake: Build"
3. Or press **F7**
4. Watch build output in Terminal panel

### Running Tests in VS Code

#### Opening Test Explorer
1. Click the **Testing** icon in Activity Bar (left sidebar) - looks like a flask 🧪
2. Or **View → Testing**

#### C++ Tests (GTest)
- Automatically discovered by CMake Tools
- Listed under **CMake** node in Test Explorer
- Click ▶️ next to any test to run it
- Click ▶️ at the top to run all C++ tests

#### Python Tests
- Automatically discovered by Python extension
- Listed separately in Test Explorer
- Click ▶️ to run individual or all tests
- Results show inline with ✅/❌

#### Run All Tests (C++ + Python)
- Click **Run All Tests** button at top of Test Explorer
- Both suites run together!

### Daily Workflow (After Setup)

```
1. Open folder in VS Code (File → Open Folder)
2. Build: Click "Build" in status bar or press F7
3. Test: Open Test Explorer (flask icon) → Run All
```

**No command line CMake needed!**

### Troubleshooting VS Code

**Problem: CMake not configuring automatically**
- Solution: **Ctrl+Shift+P** → "CMake: Delete Cache and Reconfigure"

**Problem: Can't find Python virtual environment**
- Solution: 
  - Check `venv/` folder exists
  - **Ctrl+Shift+P** → "Python: Select Interpreter"
  - Browse to `venv/bin/python`

**Problem: Tests not appearing**
- C++ tests: 
  - **Ctrl+Shift+P** → "CMake: Build"
  - Wait for build to complete
  - **Ctrl+Shift+P** → "Test: Refresh Tests"
- Python tests:
  - Make sure correct Python interpreter selected
  - **Ctrl+Shift+P** → "Python: Discover Tests"

**Problem: Need to rebuild from scratch**
```bash
# In VS Code terminal
rm -rf build
# Then: Ctrl+Shift+P → CMake: Configure
```

---

## 🔄 Switching Between IDEs

The project is configured to work seamlessly in both IDEs:

### Configuration Files

| File | Purpose | Used By |
|------|---------|---------|
| `CMakePresets.json` | Modern CMake presets | VS Code, VS 2022, command line |
| `.vscode/settings.json` | VS Code workspace settings | VS Code |
| `.vscode/extensions.json` | Recommended extensions | VS Code |

**Note:** We use `CMakePresets.json` (the modern CMake standard) instead of VS 2022's legacy `CMakeSettings.json`. This makes the project portable across all IDEs and tools.

### Build Directories

Both IDEs respect the build locations:
- **VS 2022**: `build/x64-Debug`, `build/x64-Release`
- **VS Code**: `build/linux-debug`, `build/linux-release`

No conflicts! You can even work on both simultaneously.

---

## 📋 Quick Reference

### Visual Studio 2022 Shortcuts
| Action | Shortcut |
|--------|----------|
| Build All | Ctrl+Shift+B |
| Open Test Explorer | Ctrl+E, T |
| Run All Tests | Ctrl+R, A |
| Solution Explorer | Ctrl+Alt+L |
| Output Window | Ctrl+Alt+O |

### VS Code Shortcuts
| Action | Shortcut |
|--------|----------|
| Command Palette | Ctrl+Shift+P |
| Build | F7 |
| Open Terminal | Ctrl+` |
| Test Explorer | Ctrl+Shift+T |
| CMake: Build | Shift+F7 |

---

## ✅ Verification Checklist

After setup, verify everything works:

- [ ] Virtual environment created (`venv/` folder exists)
- [ ] Project opens without errors in IDE
- [ ] CMake configuration succeeds
- [ ] Build completes successfully
- [ ] Test Explorer shows both C++ and Python tests
- [ ] All 23 tests pass (12 C++ + 11 Python)
- [ ] Can edit code and rebuild

If all checked ✅, you're ready to develop!

---

## 💡 Pro Tips

### Visual Studio 2022
- Right-click any file → **Open Folder in File Explorer** for quick access
- Use **CMake Targets View** in Solution Explorer to see build structure
- **Output → CMake** shows detailed configuration logs
- Pin Test Explorer for always-visible test status

### VS Code
- Status bar shows current kit, variant, and build status at a glance
- **CMake Tools** extension adds many useful commands to Command Palette
- Configure keyboard shortcuts for frequent CMake commands
- Use **Problems** panel (Ctrl+Shift+M) to see all build errors/warnings

---

**No command line CMake required!** Just open the folder, build, and test. 🚀
