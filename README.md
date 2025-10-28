# simulations_analysis_SPaRKLE

Repository with codes and data for the analysis of Geant4 simulations of the Small Particle Recognition Kit for Low Energies (SPaRKLE).

## 📁 Repository Structure

```
simulations_analysis_SPaRKLE/
├── data/           # Raw simulation data files
├── analysis/       # Analysis scripts and notebooks
├── results/        # Analysis outputs and plots
└── docs/           # Documentation and notes
```

## 🚀 How to Upload Files from Your Computer

**New to Git?** Check out the [Quick Start Guide](QUICK_START.md) for a simplified walkthrough.

There are three main ways to upload your files to this repository:

### Method 1: Using Git Command Line (Recommended)

1. **Clone the repository** (if you haven't already):
   ```bash
   git clone https://github.com/NicoVentu01/simulations_analysis_SPaRKLE.git
   cd simulations_analysis_SPaRKLE
   ```

2. **Copy your files** to the appropriate directory:
   - Simulation data → `data/`
   - Analysis scripts → `analysis/`
   - Results/plots → `results/`
   - Documentation → `docs/`

3. **Add your files to git**:
   ```bash
   git add data/your_file.txt        # Add specific file
   # or
   git add data/                      # Add entire directory
   ```

4. **Commit your changes**:
   ```bash
   git commit -m "Add simulation data files"
   ```

5. **Push to GitHub**:
   ```bash
   git push
   ```

### Method 2: Using GitHub Web Interface

1. Navigate to this repository on GitHub
2. Click into the directory where you want to upload files (e.g., `data/`)
3. Click the **"Add file"** button → **"Upload files"**
4. Drag and drop your files or click **"choose your files"**
5. Add a commit message describing your upload
6. Click **"Commit changes"**

### Method 3: Using GitHub Desktop

1. Open GitHub Desktop
2. Clone this repository (File → Clone repository)
3. Use your file manager to copy files into the local repository folder
4. GitHub Desktop will show the changes
5. Add a commit message and click "Commit to main"
6. Click "Push origin" to upload

## 📝 File Organization Tips

- Create subdirectories within each folder to organize your files by type, date, or experiment
- Use descriptive filenames
- Add README files in subdirectories to explain their contents
- See the README in each directory for specific guidelines

## ⚠️ Important Notes

- **Large Files**: Binary data files (*.root, *.dat) are excluded by `.gitignore` to keep the repository size manageable
- For files larger than 100MB, consider using [Git LFS](https://git-lfs.github.com/) or external storage
- Always pull the latest changes before pushing: `git pull`

## 🔧 Getting Started

Each directory contains its own README with specific instructions:
- [data/README.md](data/README.md) - For simulation data files
- [analysis/README.md](analysis/README.md) - For analysis scripts
- [results/README.md](results/README.md) - For analysis outputs
- [docs/README.md](docs/README.md) - For documentation

## 📚 About SPaRKLE

This repository contains analysis tools for Geant4 simulations of the Small Particle Recognition Kit for Low Energies.
