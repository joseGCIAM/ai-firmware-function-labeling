# ADR-001: Grade AI Function Labels Against Open-Source Code, With a Control Binary

## Status
Accepted — December 2026

## Context
I wanted to know how often an AI model names functions correctly in a stripped firmware binary. The model's own explanation can't answer that. A label can sound right and still be wrong, and I can't check 145 functions by eye. The binary (`verstage.bin` from my Chromebook) is built from coreboot and vboot, which are open source. That gives me an answer key. But it also means the model may have seen the code in training, so a high score could come from memory.

## Options Considered

### Option A: Spot-check labels by hand
**Pros:**
- Fast. No grading pipeline to build.

**Cons:**
- I'd only check the labels I was curious about, which biases the sample.
- No number I could defend, and nothing someone else could rerun.

### Option B: Grade every label against the open-source code
**Pros:**
- Every row gets a grade with a written reason, and the source is pinned to exact revisions so anyone can check it.
- The CSVs are small, so a script can recompute every number.

**Cons:**
- Can't separate reverse engineering from memory of vboot.
- The grader is another model, so the grades are only as strict as it is.

### Option C: Option B plus a control binary the model has never seen
**Pros:**
- A program written for this experiment can't be in any training set. If the model does just as well on it, memory isn't carrying the verstage score.
- Its symbol table is an exact answer key, so no source matching is needed.

**Cons:**
- It's small (41 functions), so only a large gap would show up.
- Claude wrote it from a skeleton using my constants, so it may be easier for Claude to read than real firmware.

## Decision
Option C. Each run follows the same rules: the labeling rules live in a CLAUDE.md, the labeler can't edit the Ghidra program, every output is set read-only and hashed when it's done, and corrections go in new files. Predictions for the control set were written down before it was labeled.

## Consequences
The numbers are reproducible: `scripts/score.py --check` recomputes them and CI fails if anything drifts. The cost is that anything I learn later can't fix an old file. Mistakes stay visible and get explained in the README. The control set rules out a big recall effect, about 20 points or more, but not a small one.

## Amendment — December 2026

After pass 1, I checked the Claude Code session log for the grading run. The grader had read the labels file before it wrote down any source matches. That's an anchoring risk: it could have leaned toward agreeing with the labels.

For the two uncalled functions graded afterward, the grader's instructions split the work into Phase A (write `key_extra.csv` from the binary and the source) and Phase B (only then open the labels). The session log confirms the key was written first. A full re-grade of pass 1 in that order is the next step, and it'll go in a new file.
