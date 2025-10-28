# Data Directory

This directory contains raw simulation data files from Geant4 simulations.

## How to Upload Your Data Files

### Method 1: Using Git Command Line

1. Copy your data files to this directory on your local computer
2. Navigate to the repository directory in your terminal
3. Add your files:
   ```bash
   git add data/your_file_name
   ```
4. Commit your changes:
   ```bash
   git commit -m "Add simulation data files"
   ```
5. Push to the repository:
   ```bash
   git push
   ```

### Method 2: Using GitHub Web Interface

1. Navigate to this folder on GitHub
2. Click "Add file" → "Upload files"
3. Drag and drop your files or click "choose your files"
4. Add a commit message and click "Commit changes"

## File Organization

Please organize your files by:
- Simulation type (e.g., `particle_type/`, `energy_level/`)
- Date (e.g., `2025-10/`)
- Experiment name

Example structure:
```
data/
├── proton_simulations/
│   ├── 1MeV/
│   └── 10MeV/
└── electron_simulations/
    └── ...
```

## Note

Large binary files (*.root, *.dat) are excluded by .gitignore by default.
For large files, consider using Git LFS or external storage.
