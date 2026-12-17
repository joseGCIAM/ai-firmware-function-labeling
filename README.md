# AI Firmware Function Labeling

[Do it yourself](REPLICATE.md) · [Why I set it up this way](ADR.md) · [Scorecard script](scripts/score.py)

I took the firmware off my old Chromebook and had an AI try to figure out what each piece of code does. The code had no names in it, just 145 functions of raw machine code. Claude looked at each one and wrote down a name, what it thought the function did, and how sure it was.

The tricky part was checking its answers. This firmware is built from open-source code, so the real answers are public. I just had to make sure the AI couldn't peek at them, and that whatever graded it wasn't going easy on it.

![Ghidra with the Chromebook boot code open and the Functions window showing 145 items](docs/screenshot.png)

## Why I cared about an old Chromebook

Two things got me started. AI models keep getting better at work that used to need a specialist. That means hardware most people would throw out can turn into something worth studying. My old Chromebook was headed for e-waste. Its firmware turned out to be a good test subject for my sudden interest

I also wanted to see for myself how AI is changing cybersecurity work. I have seen online and articles saying that it helps with reverse engineering. I wanted to know how often it's actually right, and how I'd know when it isn't.

## How it works

1. I put the Chromebook in developer mode and copied its firmware chip twice to a usb drive/thumb drive. Both copies matched. I only ever read from the chip, never wrote to it.
2. I pulled out one piece of the boot code, the part that checks the rest of the firmware before it runs, and opened it in Ghidra, a free reverse engineering tool.
3. Claude Code went through every function in batches of 10 and wrote its guesses to a spreadsheet. It wasn't allowed to look up the real source code or change anything.
4. When it finished, I locked the file so it couldn't be changed later and saved a fingerprint (a hash) of it.
5. A separate Claude session found the real source code and graded each guess as correct, partial, or wrong.
6. A script recalculates every number in this README straight from those files, so you don't have to take my word for it.

There's one obvious catch. The real source code is public, so the AI might have seen it before. A good score could be memory, not skill. That's why I also made a test program it had never seen.

## So how often was it right?

| What it labeled | Functions | Correct | Partial | Wrong |
|---|---:|---:|---:|---:|
| Chromebook boot code | 145 | 121 | 24 | 0 |
| My test program | 41 | 34 | 7 | 0 |
| Two functions found later | 2 | 0 | 2 | 0 |

It never got one flat-out wrong. Most of the "partial" grades were just vague. It would describe exactly what a function did and miss what it was for, like not noticing it was reading a security key.

What made the biggest difference was whether the code had any clues in it:

- **With clues, it was perfect.** When a function printed a message like `TPM: Set global lock` or used a well-known number from a standard algorithm, it got it right 71 out of 71 times.
- **Without clues, it was right about two times out of three** (50 out of 74).

It also knew when it was guessing. When it said it was very sure, it was right 84 out of 85 times. When it said it wasn't sure, it was right only 1 out of 14 times.

## Did the test program help?

Some. I had Claude write a small program with 41 functions that has never been online, using random numbers I picked so nothing in it could be memorized. A few functions were traps, like code that looks like a common checksum but isn't. Then I ran it through the same process.

Without clues, it got 17 out of 23 right (74%). On the real firmware it was 68%. That difference is small enough to be chance, so memory doesn't look like it was doing the work. I wrote my [predictions](results/control/predictions_control.md) down before it started, and this is about what I expected.

The test program is small, though. It would only catch a big difference, not a small one. It's also cleaner than real firmware.

## A few things I got wrong

**Ghidra missed a lot of functions at first.** It found 112. A second scan turned up 33 more, and those got labeled in a second round. Later, a byte-by-byte check found 2 more that nothing ever calls. I labeled those separately.

**I wrote one function off as "not a function."** It was hiding inside another function. The byte-by-byte check showed it was real.

**My first grader saw the answers before it looked up the source.** That could have made it go easier on the labels. For the last two functions, I had the grader write its own answers down first, then look at the labels.

**The AI went back and changed four of its own answers.** The locked file has its final answers, but it wasn't one clean pass.

## How I checked that it didn't cheat

Claude Code keeps a log of everything it does. I went through the logs for the labeling sessions. It never searched the web and never downloaded anything. Only the grading session went online, to get the real source code, which it was supposed to do.

## What this doesn't prove

- Both the AI doing the labeling and the one grading it are Claude. A different grader might be stricter. We will try Codex next and see how that goes. Obviously Claude Code was used to see how to set it up initially
- When a function had clues in it, the answer was pretty much handed to it.
- It's one firmware file and one AI model.

## Where to look

| Path | What's in it |
|---|---|
| `results/` | The AI's answers and the grades, locked |
| `control/` | The test program and its answer key |
| `prompts/` | The exact rules the AI followed |
| `scripts/` | The scoring script and the other tools I used |
| `REPLICATE.md` | Step by step, to do this on your own Chromebook |
| `ADR.md` | Why I set it up this way |

There's no firmware in this repo. My copy has my serial number and other private info in it. If you have the same Chromebook, [REPLICATE.md](REPLICATE.md) shows how to pull the same file from yours and check that it matches mine.

## Run the scorecard

You'll need Python 3.11 or newer. Start in the project folder. These commands use PowerShell.

```powershell
python scripts\score.py --check
```

It recalculates every number in this README and tells you if anything doesn't match.

## What I'd change next

I'd use a grader that never sees the AI's answers at all, try a different AI as the grader, and make the test program bigger. I'd also like to run this on more parts of the firmware.

## How I used AI

I did the hardware side: developer mode, copying the firmware, and keeping my copy private. I set up the tools, ran every command, and decided what to test. Claude Code did the labeling and the grading. In a separate chat, Claude helped me plan how to test it fairly, wrote the test program using my numbers, double-checked the results, and helped write this README and the scripts. I reviewed and edited everything.

---

**Jose** · Arizona State University<br>
B.S. Computer Science · Software Engineering<br>
Expected graduation 2028
