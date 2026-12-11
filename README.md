# MiniOSLab

User-space runtime in C (C17, pthreads): allocator, thread pool, scheduler.

## Layout
- `allocator/` – custom allocator, free list, memory pool
- `threadpool/` – task queue, worker threads
- `scheduler/` – FIFO/priority scheduling, DAG dependencies
- `tests/`, `benchmarks/`, `examples/`

## Build
- `make` – compile library objects
- `make test` – build and run `tests/*.c`
- `make clean`

## Roadmap
1. Allocator  2. Split/coalesce  3. Memory pools  4. Task queue
5. Thread pool  6. Scheduler  7. Priorities/deps  8. Integration  9. Benchmarks
