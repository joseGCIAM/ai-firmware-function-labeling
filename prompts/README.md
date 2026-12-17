# Prompts

These are the exact rules each Claude Code session ran under, copied from the `CLAUDE.md` in its working folder. The only change is that absolute paths on my PC were replaced with paths in this repo.

| File | Session | Model |
|---|---|---|
| `pass1_label_CLAUDE.md` | Pass 1: labeling all 145 verstage functions | Sonnet 5.5, medium effort |
| `settings.local.json` | Tool permissions for pass 1 | — |
| `control_label_CLAUDE.md` | Labeling the 41-function control binary, launched with `--strict-mcp-config` | Sonnet 5.5, medium effort |
| `extra_label_CLAUDE.md` | Labeling the two uncalled verstage functions from raw bytes | Sonnet 5.5, medium effort |
| `extra_grade_CLAUDE.md` | Grading those two, answer key first | Opus 5.5 |
| `mcp-ghidra.template.json` | The Ghidra-only MCP config for strict runs | — |

Two things aren't here. The short messages I typed to start each batch ("label the next batch") aren't saved as files. The pass-1 and control grading sessions ran from instructions I gave in the chat. The extra-grade file uses the same rubric text, word for word.

Pass 1 allowed web search, with the coreboot, vboot, and Depthcharge source banned. The session logs show it never used it.
