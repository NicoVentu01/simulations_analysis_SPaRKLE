# Quick Start Guide

This guide will help you quickly get started with uploading your simulation files.

## For First Time Users

### Step 1: Get the Repository on Your Computer

**Option A - Using Git (Recommended)**
```bash
git clone https://github.com/NicoVentu01/simulations_analysis_SPaRKLE.git
cd simulations_analysis_SPaRKLE
```

**Option B - Download ZIP**
1. Click the green "Code" button on GitHub
2. Select "Download ZIP"
3. Extract the ZIP file to your preferred location

### Step 2: Add Your Files

Copy your files to the appropriate folders:
- **Simulation data** → `data/` folder
- **Analysis scripts** → `analysis/` folder
- **Results/plots** → `results/` folder
- **Documentation** → `docs/` folder

### Step 3: Upload to GitHub

**If you used Git (Option A):**
```bash
# Add all new files
git add .

# Commit with a message
git commit -m "Add my simulation files"

# Push to GitHub
git push
```

**If you downloaded ZIP (Option B):**
1. Go to the repository on GitHub
2. Navigate to the folder where you want to upload
3. Click "Add file" → "Upload files"
4. Drag and drop your files
5. Click "Commit changes"

## Common Commands

```bash
# Check what files have changed
git status

# Add specific file
git add path/to/file.txt

# Add all files in a directory
git add data/

# See what changes were made
git diff

# Pull latest changes from others
git pull

# Push your changes to GitHub
git push
```

## Need Help?

- See the main [README.md](README.md) for detailed instructions
- Check the README in each folder for specific guidelines
- Contact the repository owner if you have questions

## Tips

✅ **Do:**
- Organize files in subdirectories
- Use descriptive filenames
- Add comments in your code
- Pull before pushing (`git pull` then `git push`)

❌ **Avoid:**
- Uploading very large files (>100MB) without Git LFS
- Committing sensitive data
- Making changes directly on GitHub if working locally
