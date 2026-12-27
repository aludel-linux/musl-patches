# musl with the unmodified NVIDIA driver: the trial of 2026-12-25

A prototype, for an experimental Aludel with musl. Nothing here is part of `alm`.

The patches are finished; they are in `../mimalloc` and `../nvidia`.

`13-ldso-objects-for-glibc.patch` goes on top of musl 1.2.6 with Chimera Linux's patches (chimera-linux/cports, `main/musl`,
state of 2026-12-07) and is active with `-DLIBC_NVIDIA_BUILD`. The loader sees that a file needs `libc.so.6`, gives it
`libnvcompat.so.0` as one more dependency (and with it `libgcompat`), and looks up `pthread_mutex_lock`, `trylock` and
`timedlock` for it under the names of that library. All in memory; the files of the driver are only read.

Not in this directory: `libnvcompat.c` (Chimera, `user/nvidia580/files`), gcompat at commit 06600632 (git.adelielinux.org),
mimalloc 2.5.5. `mk.sh` builds the variants, `mcc` compiles against them. The build tree was
`~/.cache/resolver-p-work/musl`.

Seen on an RTX 4050 with driver 620.85.02 of the running system, whose package verified as unchanged afterwards:

| | musl | musl with the patch |
|---|---|---|
| tls, gpucomp, glcore, eglcore, ml, glsi, libcuda with `RTLD_NOW` | only glsi loads | all seven load |
| `nvidia-smi`, the program itself unmodified | - | works |
| CUDA: a kernel over 1024 numbers | - | all right, 3 runs; glibc the same |
| Vulkan: instance, device | - | works; without the mutex functions it hangs |

Not tried: a picture on a screen, OpenGL, Wayland, video, suspend, 32 bit. Vulkan needed `host-only-for-the-trial.c`, because
the X11 libraries were the host's, built for glibc; a system with musl has its own.

## Allocators

`ab.c` THREADS OPERATIONS PASS (time, processor time, peak), `one.c` (a small program), `many.c` (every second block freed),
`back.c` (is memory given back), `bad.c` and `dup.c` (what a memory error does). jemalloc 5.4.0 was built with `CC=mcl` and
linked in as `libjemalloc.a`; mimalloc is inside of musl. Synthetic: a real program spends little
of its time here. On a busy computer, best of three or five; "ours" is what was chosen at the end of this file:

| | mallocng | mimalloc as at Chimera | **ours** | delay 0 | jemalloc | glibc |
|---|---|---|---|---|---|---|
| held after 220 MiB were freed: at once | 3 | 221 | **52** | 3 | 15 | 205 MiB |
| after 1 s / 3 s of light work | 3 / 3 | 79 / 15 | **21 / 14** | 4 / 4 | 16 / 16 | 205 / 205 MiB |
| small program | 0.1 | 2.1 | **0.4** | 0.4 | 6.2 | 0.1 MiB |
| 6 threads that take and free 16 MiB again and again | 1.38 | 0.27 | **0.31** | 1.10 | 0.30 | 0.25 s |
| 8 threads, small blocks | 0.65 | 0.04 | **0.02** | 0.03 | 0.01 | 0.01 s |
| freed twice | stops | harmless | **harmless** | harmless | same memory given out twice | stops |

`churn.c` THREADS ROUNDS is the worst case for giving memory back early, `later.c` a program that goes on with a little work.
`var.sh NAME option=value...` builds musl with other defaults of mimalloc (`THP=1` adds `03-no-huge-pages.patch`, from
Alpaquita's musl-perf 0125, with the constant written out instead of a kernel header). Chosen: `purge_delay=1
arena_purge_mult=1` with that patch.
