# xv6-riscv Counting Semaphores (Kernel Synchronization Subsystem)

Kernel-level **counting semaphore** synchronization subsystem implemented in **C** inside the **MIT xv6-riscv** operating system kernel, complete with RISC-V system call wrappers and a multi-process user-space concurrency test (`user/sem_test.c`).

![xv6-riscv Semaphore Architecture and Execution Trace](assets/xv6_semaphore_architecture.png)

## Implemented Kernel & User-Space Extensions

- **Kernel Semaphore Table (`kernel/sem.c`, `kernel/param.h`, `kernel/defs.h`, `kernel/main.c`):**
  - Fixed-capacity semaphore table (`MAX_SEMS = 128`) protected by a global allocation spinlock (`sem_array_lock`) and per-semaphore spinlocks (`sem.lock`).
  - Blocking `sem_down(id)` via xv6 `sleep()`/`wakeup()` channels while holding the semaphore spinlock to prevent lost wakeups.
  - Allocation/deallocation lifecycle (`seminit()`, `sem_create(init_value)`, `sem_free(id)`), `sem_up(id)`, and `sem_down(id)`.
- **RISC-V System Call Plumbing (`kernel/syscall.h`, `kernel/syscall.c`, `user/usys.pl`, `user/user.h`):**
  - Exposes syscalls `SYS_sem_create` (`22`), `SYS_sem_free` (`23`), `SYS_sem_down` (`24`), and `SYS_sem_up` (`25`).
- **Concurrency Verification (`user/sem_test.c`):**
  - Forks 3 concurrent worker processes competing over a semaphore initialized to `2` resources, verifying blocking acquisition, critical-section serialization, release wakeup, and clean deallocation.

## Build & Run (RISC-V Toolchain + QEMU)

```bash
make qemu
```
Inside the xv6 shell:
```sh
$ sem_test
```

> Built on top of the MIT PDOS [xv6-riscv](https://github.com/mit-pdos/xv6-riscv) teaching OS kernel (MIT License; see [`LICENSE`](LICENSE) and [`README`](README)).
