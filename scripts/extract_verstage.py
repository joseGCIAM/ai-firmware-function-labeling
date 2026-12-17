"""Carve verstage.bin out of your own relm SPI dump and check it against mine.

    python scripts/extract_verstage.py <your_dump.bin> [output.bin]

Only works for firmware Google_Relm.7287.370.0 (check with `crossystem fwid`).
It reads one LZMA stream at a fixed offset and never looks at the VPD or GBB
regions. If the SHA-256 matches, you have byte-identical code to what was
labeled here. Your dump itself stays private: it holds your serial number and
device secrets.
"""
import hashlib
import lzma
import sys
from pathlib import Path

DUMP_SIZE: int = 8388608
VERSTAGE_OFFSET: int = 0x727DC4          # start of the LZMA (ALONE) stream in the dump
VERSTAGE_SIZE: int = 37932
VERSTAGE_SHA256: str = "d3e7e6df8508422a4a82ec17661b63a82cce8e2805c6b03933adf303de37fb10"
READ_LIMIT: int = 0x40000                 # more than enough compressed bytes


def main() -> int:
    if len(sys.argv) < 2:
        print("usage: python scripts/extract_verstage.py <your_dump.bin> [output.bin]")
        return 2
    dump_path: Path = Path(sys.argv[1])
    out_path: Path = Path("verstage.bin")
    if len(sys.argv) > 2:
        out_path = Path(sys.argv[2])

    size: int = dump_path.stat().st_size
    if size != DUMP_SIZE:
        print("warning: dump is " + str(size) + " bytes, expected " + str(DUMP_SIZE))

    with open(dump_path, "rb") as handle:
        handle.seek(VERSTAGE_OFFSET)
        compressed: bytes = handle.read(READ_LIMIT)

    decompressor: lzma.LZMADecompressor = lzma.LZMADecompressor(format=lzma.FORMAT_ALONE)
    try:
        data: bytes = decompressor.decompress(compressed)
    except lzma.LZMAError as error:
        print("no LZMA stream at 0x%X: %s" % (VERSTAGE_OFFSET, error))
        print("your firmware is probably a different version; see REPLICATE.md")
        return 1
    if not decompressor.eof:
        print("LZMA stream did not end inside the first 0x%X bytes" % READ_LIMIT)
        return 1

    digest: str = hashlib.sha256(data).hexdigest()
    print("decompressed " + str(len(data)) + " bytes, sha256 " + digest)
    if len(data) != VERSTAGE_SIZE or digest != VERSTAGE_SHA256:
        print("MISMATCH: not the verstage.bin used in this experiment")
        return 1
    with open(out_path, "wb") as handle:
        handle.write(data)
    print("MATCH: wrote " + str(out_path) + " (byte-identical to the labeled binary)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
