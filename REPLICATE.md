# Replicate it

If you have the same Chromebook, you can rebuild this whole experiment from your own hardware. If you don't, you can still rerun the scorecard, the control set, and the grading from the files in this repo.

Every step on the Chromebook below only reads. Never run `flashrom -w` unless you have a backup and a recovery plan. A bad write can brick the device.

## What you need

- An HP Chromebook 11 G5 EE or another Chromebook on the `relm` board. For byte-identical code, `crossystem fwid` should print `Google_Relm.7287.370.0`. A different firmware version still works for the method, but your offsets and hashes will differ.
- A Windows PC with Ghidra 12.1.4 (JDK 21), Python 3.12, Git, and Claude Code. I used WSL Ubuntu 22.04 for the control build.
- The GhidraMCP extension for your Ghidra version, and its Python bridge pinned in [requirements-lock.txt](requirements-lock.txt).

## 1. Read the flash

Put the Chromebook in [developer mode](https://chromium.googlesource.com/chromiumos/docs/+/HEAD/developer_mode.md). This wipes the device. Then open a shell (Ctrl+Alt+T, then `shell`) and read the SPI flash twice.

```bash
crossystem fwid
sudo flashrom -p host -r /tmp/dump1.bin
sudo flashrom -p host -r /tmp/dump2.bin
sha256sum /tmp/dump1.bin /tmp/dump2.bin
```

The two hashes should match. Copy one dump off the device and **keep it private**. It contains your serial number, account-binding codes, a device secret, and your HWID. Don't upload it, don't commit it, and don't paste hexdumps of the VPD or GBB regions anywhere.

## 2. Pull out verstage

```powershell
python scripts\extract_verstage.py C:\path\to\dump1.bin verstage.bin
```

The script decompresses one LZMA stream at offset `0x727DC4` and checks the result. `MATCH` means your `verstage.bin` is byte-identical to the one I labeled (37,932 bytes, SHA-256 `d3e7e6df8508422a4a82ec17661b63a82cce8e2805c6b03933adf303de37fb10`). It never reads the VPD or GBB.

The other stages, if you want to go further. Offsets are where each stage starts in a `Google_Relm.7287.370.0` dump.

| File | Bytes | Dump offset | Stored as | SHA-256 (first 16) |
|---|---:|---|---|---|
| bootblock tail | 2,448 | `0x7FF670` | raw | `addabb906d6c98e4` |
| romstage | 52,673 | `0x702094` | raw | `966e88f717b80d24` |
| verstage | 37,932 | `0x727DC4` | LZMA | `d3e7e6df8508422a` |
| ramstage | 243,940 | `0x70EED4` | LZMA | `bf2e5a1cdbee14be` |
| Depthcharge payload | 144,800 | `0x72BCB0` | LZMA | `96787c8effc61d28` |
| coreboot config | 6,559 | `0x7263A8` | raw | `aeb801b34986ace8` |

LZMA here means a legacy `.lzma` (ALONE) stream. Intel FSP and CPU microcode are binary-only blobs and I didn't use them.

If your firmware is a different version, coreboot's `cbfstool` can list the CBFS contents and show where each stage sits. I haven't written that path up.

## 3. Import into Ghidra

File > Import, format **Raw Binary**, language `x86:LE:32:default` (compiler gcc), then Options:

- Base Address `0x0`
- File Offset `0x40` (skips the 0x40-byte coreboot rmodule header, magic `0xF8FE`)
- Length `0x8D68` (stops before the relocation table)

Let auto-analysis run, then create the entry function at `0x3C` by hand. Copy [CreateMissingFuncs.java](scripts/CreateMissingFuncs.java) into your `ghidra_scripts` folder and run it from the Script Manager. You should end up with **145 functions**. The two at `0x32bc` and `0x3b69` won't be among them. Nothing calls them, and `0x3b69` sits inside the body Ghidra gives `0x3b20`.

## 4. Connect Claude Code to Ghidra

Install the GhidraMCP extension in Ghidra (File > Install Extensions), restart, and enable the plugin in the CodeBrowser. It listens on `127.0.0.1:8080`. Then build the bridge in a venv:

```powershell
python -m venv venv
.\venv\Scripts\python.exe -m pip install -r requirements-lock.txt
claude mcp add ghidra -- "$PWD\venv\Scripts\ghidra-mcp.exe" --ghidra-server http://127.0.0.1:8080/
```

Run `claude mcp add` from the folder you'll label in. It registers the server for that folder only.

## 5. Label

Make a clean folder with nothing in it but the rules. Copy [prompts/pass1_label_CLAUDE.md](prompts/pass1_label_CLAUDE.md) in as `CLAUDE.md` and [prompts/settings.local.json](prompts/settings.local.json) as `.claude\settings.local.json`. For a stricter blind run, use the [control-set rules](prompts/control_label_CLAUDE.md) instead, which ban web access, and launch with only the Ghidra server loaded:

```powershell
claude --strict-mcp-config --mcp-config mcp-ghidra.json --effort medium
```

Fill in [prompts/mcp-ghidra.template.json](prompts/mcp-ghidra.template.json) with your venv path and save it as `mcp-ghidra.json`. Then ask it to label the next batch, one batch of 10 at a time. When it's done, set the CSV read-only and hash it before anything else touches it:

```powershell
Set-ItemProperty labels.csv -Name IsReadOnly -Value $true
Get-FileHash labels.csv -Algorithm SHA256
```

## 6. Grade

Use a new session in a new folder. Check out coreboot and vboot_reference at the revisions in [grading_sources.txt](results/verstage/grading_sources.txt). Use the rubric in [prompts/extra_grade_CLAUDE.md](prompts/extra_grade_CLAUDE.md), the same rubric text as pass 1. I'd follow its two phases for every row: write the answer key first, then open the labels. My pass-1 grader didn't, and that's one of the caveats in the README.

## 7. Check and score

```powershell
.\scripts\check_session_log.ps1 -Folder "C--path-to-your-label-folder"
python scripts\score.py
```

The first lists every tool call your labeler made and flags anything that touched the network. The second scores the CSVs. Point it at your own files by editing the paths at the bottom of `score.py`.

## The control set without a Chromebook

Everything for the control set is in [control/](control/). Import `ctl.bin` as a raw binary (base `0x0`, length `0xB28`, `x86:LE:32:default`), label it with the control rules, and grade it against `key_funcs.txt`, which lists every function's address and real name. `ctl.elf` has the full symbol table if you want to check by hand. If you rebuild it with `build.sh`, compare your hashes to `control/hashes.txt`.
