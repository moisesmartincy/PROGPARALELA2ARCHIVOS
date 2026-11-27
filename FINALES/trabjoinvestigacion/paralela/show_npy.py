import numpy as np
import sys

path = sys.argv[1] if len(sys.argv) > 1 else r"output_serial_demo\step_0000.npy"
try:
    a = np.load(path)
except Exception as e:
    print('Error loading', path, '-', e)
    sys.exit(2)
print('file:', path)
print('shape:', a.shape)
print('dtype:', a.dtype)
try:
    amin = a.min()
    amax = a.max()
    print('min:', amin, 'max:', amax)
except Exception:
    pass
