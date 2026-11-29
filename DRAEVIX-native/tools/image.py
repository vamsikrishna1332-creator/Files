from pathlib import Path
import sys
boot=Path(sys.argv[1]).read_bytes();kernel=Path(sys.argv[2]).read_bytes()
assert len(boot)==512, f'boot sector must be 512 bytes, got {len(boot)}'
assert len(kernel)<=64*512, f'kernel too large for initial bootloader: {len(kernel)} bytes'
assert boot[-2:]==b'\x55\xaa'
out=Path('build/draevix.img')
out.write_bytes((boot+kernel.ljust(64*512,b'\0')).ljust(1440*1024,b'\0'))
print(f'Wrote {out}, kernel {len(kernel)} bytes')
