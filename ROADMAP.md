# libargus Roadmap

## Planned

### Disassembler
- x86/x86-64 minimum-length disassembly
- ARM/AArch64 fixed-width instruction decode
- Integration with slice API for in-place disassembly over mmap'd data

### Control Flow Graph
- Basic block extraction from disassembled code
- Predecessor/successor edge construction
- DOT export for visualization

### Checksum Fixer
- CRC32, Adler-32 detection and patching
- PE header checksum recalculation
- PNG IDAT/IEND CRC patching

### String Enhancements
- UTF-16 LE/BE extraction
- BOM detection
