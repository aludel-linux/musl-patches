# musl for Aludel: another allocator, and NVIDIA's driver

Patches for musl 1.2.6. The recipe `sys-libs/musl` in
[overlay](https://github.com/aludel-linux/overlay) uses them, and each directory works without the other.
They are for the experimental Aludel with musl; the ordinary one has glibc and needs none of this.

## `mimalloc/`: USE=mimalloc

musl's own allocator has one lock for all threads. This puts mimalloc 2.5.5 into musl in its place, hardened.

| | musl | with mimalloc | glibc |
|---|---|---|---|
| 8 threads, 3 million small blocks | 0.65 s | 0.02 s | 0.01 s |
| held after 220 MiB were freed | 3 MiB | 52 MiB, 14 after 3 s of light work | 205 MiB |
| a small program | 0.1 MiB | 0.4 MiB | 0.1 MiB |

Small test programs on a busy computer; a real program spends little of its time here. Put `mimalloc-2.5.5` into the source of
musl as `mimalloc`, copy `mimalloc.c` to `mimalloc/src` and `mimalloc-verify-syms.sh` beside musl's `configure`, apply the
patches in their order, and build:

    ./configure --with-malloc=external ...
    make MALLOC_DIR=external 'EXTRA_OBJ=$(srcdir)/src/malloc/external/mimalloc.o'

64 bits only.

## `nvidia/`: USE=glibc-objects

musl's loader then takes files that were built for glibc as they are. **It does not change them**: NVIDIA's licence forbids
that for what it delivers in binary form. Chimera Linux, where most of this comes from, uses `patchelf` for the same end.
Build musl with `-DLIBC_NVIDIA_BUILD`. At run time it needs `libnvcompat.so.0` (from `libnvcompat.c`), and that needs
`libgcompat.so.0` of gcompat, commit 06600632 or later.

**The kernel's side does not care about musl.** NVIDIA's open and its closed kernel modules speak the same to its libraries;
only the version has to be the same as theirs. Which card needs which module is as everywhere:

| Card | Module | Driver |
|---|---|---|
| GTX 750 to GTX 10xx | closed only | 580 |
| GTX 16xx, RTX 20xx to 40xx | either | 580: either; from 595 on Gentoo has the open one only |
| RTX 50xx and later | open only | 580 or later |

Seen working by us with the open module, 620.85.02, on an RTX 4050: `nvidia-smi`, computing with CUDA, a Vulkan device. By
Chimera Linux, with its changed files, also on a GTX 980 Ti, which works with the closed module only. Not tried by us: the
closed module, a picture on a screen, OpenGL, Wayland, video, suspend, 32 bits (musl in Gentoo has none).

## Whose they are

Every patch says at its top where it comes from and what was changed. Chimera Linux: `licenses/Chimera-cports.md` (its patches
are free to use, `libnvcompat.c` and `mimalloc.c` are BSD-2). Alpaquita Linux: its `musl-perf` is under musl's licence, MIT.
Ours are MIT, too, so that musl stays what it is, and so are the programs in `research/`.

`pack.sh` makes the archive for a release. `research/` has the tests and what they said.
