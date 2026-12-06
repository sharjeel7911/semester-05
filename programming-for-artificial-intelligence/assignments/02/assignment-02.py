# ============================== IMPORTS ==============================
import ast
import csv
import os
import time
from collections.abc import Iterator
from functools import wraps

import matplotlib.pyplot as plt
import numpy as np
import wfdb
from scipy.signal import butter, filtfilt, find_peaks


# ============================== UTILITIES ==============================
def timer(func: callable) -> callable:
    """
    Decorator that reports execution time of the wrapped function.
    """

    @wraps(func)
    def wrapper(*args, **kwargs):
        start_time = time.perf_counter()
        result = func(*args, **kwargs)
        elapsed = time.perf_counter() - start_time
        print(f"[{func.__name__}] completed in {elapsed:.4f} seconds")
        return result

    return wrapper


# ============================== TASK 4: METADATA FILTERING ==============================
def get_target_mapping(mapping_csv_path: str) -> dict:
    """
    Reads scp_statements.csv and returns a dictionary mapping
    codes to 'MI' (Myocardial Infarction) or 'NORM' (Normal).
    """
    target_map = {}
    with open(mapping_csv_path, mode="r", newline="") as file:
        reader = csv.DictReader(file)
        scp_code_col = reader.fieldnames[0]  # gets the first col header
        for row in reader:
            diagnostic_class = row.get("diagnostic_class", "").strip().upper()
            if diagnostic_class in {"MI", "NORM"}:
                code = row[scp_code_col].strip().upper()
                target_map[code] = diagnostic_class
    return target_map


def patient_record_generator(database_csv_path: str, target_mapping: dict) -> Iterator:
    """
    Generator that streams ptbxl_database.csv and yields patient
    records matching 'MI' or 'NORM' diagnostic criteria.
    """
    with open(database_csv_path, mode="r", newline="") as file:
        reader = csv.DictReader(file)
        for row in reader:
            scp_codes = ast.literal_eval(row["scp_codes"])
            matched_labels = {
                target_mapping[code.upper()]
                for code in scp_codes
                if code.upper() in target_mapping
            }
            if not matched_labels:
                continue

            # Prioritize MI if both MI and NORM codes appear; otherwise take the single label
            label = "MI" if "MI" in matched_labels else "NORM"
            yield {
                "patient_id": int(float(row["patient_id"])),
                "file_name": row["filename_hr"].strip(),
                "label": label,
            }


# ============================== TASK 1: BASELINE WANDER CORRECTION ==============================
def load_ecg_signal(record_path: str) -> tuple[np.ndarray, float]:
    """
    Load 12-lead ECG record via wfdb as (12, num_samples) float32 array.
    """
    record = wfdb.read_record(
        record_path, layout="uniform"
    )  # Read record in uniform layout (signals, fields)

    signals = record.signals.values  # Extract signals
    fs = record.metadata.fs  # Extract sampling frequency

    return signals.T.astype(np.float32), float(
        fs
    )  # Take Transpose to make it (12, num_samples) and convert to float32


def correct_baseline_wander(
    signal: np.ndarray, fs: float = 500.0, cutoff_hz: float = 0.5, order: int = 4
) -> np.ndarray:
    """
    Remove < 0.5 Hz baseline wander across all 12 leads using NumPy broadcasting.
    """
    nyquist = (
        0.5 * fs
    )  # Nyquist frequency(This freq is the highest frequency that can be represented by the sampling frequency) is half of the sampling frequency
    b, a = butter(
        order, cutoff_hz / nyquist, btype="low", analog=False
    )  # Design butterworth filter using normalizec cutoff frequency
    reference_channel = np.mean(
        signal, axis=0
    )  # Take mean of all channels to get reference channel
    baseline = filtfilt(
        b, a, reference_channel
    ).astype(
        np.float32
    )  # Apply filter to reference channel. filtfilt is used to apply the filter to the signal in a forward and backward direction to avoid phase distortion
    return signal - baseline[np.newaxis, :]  # Subtract baseline from all channels


# ============================== TASK 2: PAN-TOMPKINS R-PEAK DETECTION ==============================
def detect_r_peaks_pan_tompkins(
    lead2_signal: np.ndarray, fs: float = 500.0
) -> np.ndarray:
    """
    Detect R-peak indices on Lead-2 using the Pan-Tompkins pipeline:
      1. Bandpass filter (5-15 Hz)
      2. Differentiation
      3. Squaring
      4. Moving window integration (150 ms = 75 samples at 500 Hz)
      5. Dynamic thresholding + peak detection
    """
    nyquist = 0.5 * fs
    b, a = butter(
        2, [5.0 / nyquist, 15.0 / nyquist], btype="bandpass"
    )  # Design a 2nd order Butterworth bandpass filter with cutoff frequencies of 5 Hz and 15 Hz, normalized by the Nyquist frequency. This filter will allow frequencies between 5 and 15 Hz to pass through while attenuating frequencies outside this range.
    filtered = filtfilt(
        b, a, lead2_signal
    )  # Apply the bandpass filter to the Lead-2 signal using zero-phase filtering (filtfilt) to avoid phase distortion. The filtered signal will have reduced noise and baseline wander, making it easier to detect R-peaks.

    # Differentiation & squaring
    diff_signal = np.diff(filtered, prepend=filtered[0])
    squared = diff_signal**2

    # Moving window integration (150 ms -> 75 samples at 500 Hz)
    window_size = max(1, int(round(0.150 * fs)))
    window = np.ones(window_size, dtype=np.float32) / window_size
    integrated = np.convolve(
        squared, window, mode="same"
    )  # convolve is used to apply the moving window integration to the squared signal

    # Dynamic threshold: fraction of mean + std (or adaptive percentile/mean)
    threshold = np.mean(integrated) + 0.5 * np.std(integrated)
    min_distance = int(0.25 * fs)  # 250 ms refractory period
    peaks, _ = find_peaks(integrated, height=threshold, distance=min_distance)
    return peaks, integrated, float(threshold)


# ============================== TASK 3: BEAT SLICING & STORAGE ==============================
def extract_and_save_beats(
    signal: np.ndarray,
    r_peaks: np.ndarray,
    patient_id: int,
    label: str,
    output_dir: str,
    beat_counter: int,
    csv_writer: csv.writer,
) -> int:
    """
    Slice [R - 125 : R + 251] (376 samples) across all 12 channels,
    save as float32 .npy files, and log to master CSV.
    """
    total_samples = signal.shape[1]
    for r_idx in r_peaks:
        if r_idx < 125 or (r_idx + 250) >= total_samples:
            continue

        beat = signal[:, r_idx - 125 : r_idx + 251].astype(np.float32)
        file_name = f"beat{beat_counter}.npy"
        np.save(os.path.join(output_dir, file_name), beat)
        csv_writer.writerow([patient_id, file_name, label])
        beat_counter += 1

    return beat_counter


# ============================== VISUALIZATION ==============================
def plot_ecg_pipeline(
    raw: np.ndarray,
    cleaned: np.ndarray,
    r_peaks: np.ndarray,
    integrated: np.ndarray,
    threshold: float,
    patient_id: int,
    label: str,
) -> None:
    """
    Plot baseline correction, Pan-Tompkins R-peaks, and integrated signal.
    """
    plt.style.use("seaborn-v0_8-whitegrid")
    fig, axes = plt.subplots(3, 1, figsize=(12, 9))

    # 1. Raw vs Cleaned Lead-2
    axes[0].plot(raw[1, :2000], label="Raw Lead-2", alpha=0.6, color="gray")
    axes[0].plot(
        cleaned[1, :2000], label="Cleaned Lead-2", color="#1f77b4", linewidth=1.2
    )
    axes[0].set_title(f"Patient {patient_id} ({label}) - Baseline Wander Correction")
    axes[0].set_ylabel("Amplitude (mV)")
    axes[0].legend(loc="upper right")

    # 2. R-Peak Detection on Lead-2
    peaks_in_view = r_peaks[r_peaks < 2000]
    axes[1].plot(
        cleaned[1, :2000], label="Cleaned Lead-2", color="#1f77b4", linewidth=1.1
    )
    axes[1].scatter(
        peaks_in_view, cleaned[1, peaks_in_view], color="red", zorder=5, label="R-Peaks"
    )
    axes[1].set_title("Pan-Tompkins R-Peak Detection (Lead-2)")
    axes[1].set_ylabel("Amplitude (mV)")
    axes[1].legend(loc="upper right")

    # 3. Integrated Signal & Dynamic Threshold
    axes[2].plot(integrated[:2000], label="Moving Window Integrated", color="#2ca02c")
    axes[2].axhline(
        threshold, color="orange", linestyle="--", label="Dynamic Threshold"
    )
    axes[2].set_title("Pan-Tompkins Integrated Signal & Threshold")
    axes[2].set_xlabel("Samples (500 Hz)")
    axes[2].set_ylabel("Energy")
    axes[2].legend(loc="upper right")

    plt.tight_layout()
    plt.savefig("ecg_visualization.png", dpi=150)
    plt.show()


# ============================== MAIN PIPELINE ==============================
@timer
def run_pipeline(
    db_path: str = "data/ptbxl_database.csv",
    statements_path: str = "data/scp_statements.csv",
    data_dir: str = "data",
    output_dir: str = "beats",
    master_csv_path: str = "master_beats.csv",
    max_records: int | None = None,
    show_plot: bool = True,
) -> None:
    os.makedirs(output_dir, exist_ok=True)
    target_map = get_target_mapping(statements_path)
    print(f"Loaded {len(target_map)} target SCP codes (MI / NORM).")

    beat_counter = 1
    processed_records = 0
    plotted = False

    with open(master_csv_path, mode="w", newline="") as csv_file:
        writer = csv.writer(csv_file)
        writer.writerow(["patient_id", "file_name", "label"])

        for record in patient_record_generator(db_path, target_map):
            if max_records is not None and processed_records >= max_records:
                break

            record_path = os.path.join(data_dir, record["file_name"])
            raw_signal, fs = load_ecg_signal(record_path)
            cleaned_signal = correct_baseline_wander(raw_signal, fs=fs)

            # Lead-2 is index 1 in standard 12-lead ordering (I, II, III, etc.)
            r_peaks, integrated, threshold = detect_r_peaks_pan_tompkins(
                cleaned_signal[1], fs=fs
            )

            # only for the first record
            if show_plot and not plotted:
                plot_ecg_pipeline(
                    raw_signal,
                    cleaned_signal,
                    r_peaks,
                    integrated,
                    threshold,
                    record["patient_id"],
                    record["label"],
                )
                plotted = True

            beat_counter = extract_and_save_beats(
                signal=cleaned_signal,
                r_peaks=r_peaks,
                patient_id=record["patient_id"],
                label=record["label"],
                output_dir=output_dir,
                beat_counter=beat_counter,
                csv_writer=writer,
            )
            processed_records += 1

    print(
        f"Processed {processed_records} records, saved {beat_counter - 1} beats "
        f"to '{output_dir}/' and logged to '{master_csv_path}'."
    )


if __name__ == "__main__":
    # max_records=10 for a quick sample run, or None for the full dataset
    run_pipeline(max_records=10, show_plot=True)
