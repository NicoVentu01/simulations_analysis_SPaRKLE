# Results Directory

This directory stores the output from your analysis scripts.

## How to Upload Your Results

### Using Git Command Line

1. Copy your result files to this directory
2. Add them to git (note: large files may be ignored by .gitignore):
   ```bash
   git add results/your_results.txt
   ```
3. Commit and push:
   ```bash
   git commit -m "Add analysis results"
   git push
   ```

## File Organization

Organize results by:
- Analysis type
- Date
- Simulation parameters

Example:
```
results/
├── energy_spectra/
├── particle_tracks/
└── summary_plots/
```

## Note

By default, large image files (*.png, *.pdf) and data files (*.root, *.dat) 
in this directory are excluded by .gitignore. If you need to commit them,
you can force add them with:
```bash
git add -f results/important_plot.png
```

Or modify .gitignore to allow specific file types.
