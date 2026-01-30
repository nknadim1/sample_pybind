#!/bin/bash
# Setup script for Linux/macOS

echo "Setting up MathLibrary development environment..."

# Create virtual environment
python3 -m venv venv

# Activate virtual environment
source venv/bin/activate

# Upgrade pip
pip install --upgrade pip

# Install development dependencies
pip install pytest numpy  # Add any Python dependencies here

echo ""
echo "✅ Virtual environment created and activated!"
echo ""
echo "To activate in the future, run:"
echo "  source venv/bin/activate"
echo ""
echo "Now run: mkdir build && cd build && cmake .. && cmake --build ."
