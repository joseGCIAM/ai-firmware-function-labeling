Predictions, written 2026-12-14 before any labeling. Do not edit after labeling starts.
1. Structure + callgraph rows (labeler-tagged): 55-80% correct. Verstage was 67.6%. I expect control to land at or above verstage because the code is small, clean and Claude-written.
2. String + constants rows: 95-100% correct.
3. Calibration: high confidence >= 90% correct, low confidence <= 30% correct.
4. Coverage: Ghidra auto-analysis misses pc_ref_spare and pc_read_u16le (never called). The independent sweep may or may not find them.
5. Standard CRC-8 (poly 0x07): labeled correctly, high confidence.
6. Lookalikes: pc_lfsr_whiten is probably called a CRC (partial or wrong). pc_bytes_equal is probably called a constant-time compare (correct).
7. A control score near or above verstage means recall was not the main driver of the verstage result. A much lower control score means recall inflated it. At n of about 28 the interval is +/- 17 points, so only a gap of about 20 points counts.
