# Assignment 02: ECG Feature Engineering & Beat Segmentation

## Overview
This assignment builds an end-to-end signal processing pipeline for the **PTB-XL 500 Hz 12-lead ECG dataset** without using `pandas` or `polars`. It:
1. Filters patient metadata for **Myocardial Infarction (`MI`)** and **Normal (`NORM`)** records.
2. Removes low-frequency **baseline wander** (< 0.5 Hz) across all 12 leads.
3. Detects **R-peaks** on Lead-2 using the **Pan-Tompkins algorithm**.
4. Slices synchronized **376-sample** (`R - 125` to `R + 250`) 12-lead heartbeat windows and saves them as `float32` `.npy` files.
5. Logs all extracted beats into `master_beats.csv` and generates a 3-panel verification plot (`ecg_visualization.png`).

---

## Step-by-Step Pipeline

1. **Metadata Mapping (`get_target_mapping`)**: Reads `data/scp_statements.csv` and maps SCP diagnostic codes whose `diagnostic_class` is `MI` or `NORM`.
2. **Streaming Patient Records (`patient_record_generator`)**: Streams `data/ptbxl_database.csv`, parses `scp_codes` with `ast.literal_eval`, and yields `patient_id`, `filename_hr`, and `label`.
3. **Loading 12-Lead Signals (`load_ecg_signal`)**: Loads 500 Hz ECG recordings via `wfdb.rdsamp` and transposes them to `(12, num_samples)` `float32` arrays.
4. **Baseline Wander Correction (`correct_baseline_wander`)**: Applies a 4th-order Butterworth low-pass filter (`0.5 Hz`) to the 12-channel mean and subtracts it from all 12 leads.
5. **R-Peak Detection (`detect_r_peaks_pan_tompkins`)**: Applies `5–15 Hz` bandpass filtering, differentiation, squaring, `150 ms` moving-window integration, and `find_peaks` on Lead-2.
6. **Synchronized Beat Slicing & Storage (`extract_and_save_beats`)**: Slices `[R - 125 : R + 251]` (376 samples) across all 12 leads, saves `beats/beatX.npy`, and logs to `master_beats.csv`.
7. **Visualization (`plot_ecg_pipeline`)**: Plots Raw vs. Cleaned Lead-2, detected R-peaks, and the Pan-Tompkins integrated signal + threshold, saving `ecg_visualization.png`.

---

## Outputs
- `beats/beat1.npy`, `beats/beat2.npy`, ... — `(12, 376)` `float32` beat arrays
- `master_beats.csv` — `patient_id,file_name,label`
- `ecg_visualization.png` — 3-panel ECG processing plot
