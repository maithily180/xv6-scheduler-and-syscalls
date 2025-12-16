# XV6 Operating System Modifications Report

## Overview
This report documents the implementation of a system call for tracking read operations and three different CPU scheduling algorithms in the xv6 operating system: First Come First Serve (FCFS), Completely Fair Scheduler (CFS), and Multi-Level Feedback Queue (MLFQ).

## Part A: getreadcount System Call

### Implementation Details
- **System Call Number**: 22 (`SYS_getreadcount`)
- **Function**: Tracks and returns the total number of bytes read by the `read()` system call across all processes since boot
- **Overflow Handling**: Wraps around to 0 when overflow occurs

### Files Modified
1. **`kernel/syscall.h`**: Added `SYS_getreadcount` system call number
2. **`kernel/syscall.c`**: Added system call table entry
3. **`kernel/sysproc.c`**: Implemented `sys_getreadcount()` function and `add_bytes_read()` helper
4. **`kernel/sysfile.c`**: Modified `sys_read()` to track bytes read
5. **`kernel/defs.h`**: Added function declaration for `add_bytes_read()`
6. **`user/readcount.c`**: Test program to verify functionality

### Testing
The `readcount.c` program successfully demonstrates:
- Initial read count retrieval
- File creation and writing
- File reading (100 bytes)
- Final read count verification
- Correct increment tracking

## Part B: CPU Scheduling Algorithms

### 1. First Come First Serve (FCFS) Scheduler

#### Implementation
- **Selection Criteria**: Process with earliest creation time (`ctime`)
- **Non-preemptive**: Process runs until completion
- **Logging**: Displays process creation times and selection decisions

#### Key Features
- Added `ctime` field to `struct proc` for creation time tracking
- Modified `allocproc()` to initialize creation time
- Implemented FCFS logic in `scheduler()` function
- Added logging for debugging and verification

#### Compilation
```bash
make clean; make qemu SCHEDULER=FCFS
```

### 2. Completely Fair Scheduler (CFS)

#### Implementation
- **Selection Criteria**: Process with smallest virtual runtime (`vruntime`)
- **Priority Support**: Nice values (-20 to 19) with weight calculation
- **Time Slice**: Dynamic calculation based on target latency (48 ticks)
- **Virtual Runtime**: Normalized by process weight

#### Key Features
- Added `nice`, `vruntime`, `time_slice`, `time_slice_used` fields to `struct proc`
- Weight calculation: `weight = 1024 / (1.25 ^ nice)`
- Target latency: 48 ticks
- Minimum time slice: 3 ticks
- Virtual runtime update after each time slice

#### Compilation
```bash
make clean; make qemu SCHEDULER=CFS
```

#### Logging
- Displays vRuntime of all runnable processes
- Shows selected process (lowest vRuntime)
- Configurable logging with `CFS_LOG` flag

### 3. Multi-Level Feedback Queue (MLFQ) Scheduler (Bonus)

#### Implementation
- **Four Priority Queues**: 0 (highest) to 3 (lowest)
- **Time Slices**: 1, 3, 9, 15 ticks respectively
- **Preemption**: Higher priority processes preempt lower priority ones
- **Aging**: Prevents starvation by promoting waiting processes

#### Key Features
- Added MLFQ-specific fields to `struct proc`
- Queue management functions: `push()`, `pop()`
- Aging mechanism to prevent starvation
- Process promotion/demotion based on behavior

#### Compilation
```bash
make clean; make qemu SCHEDULER=MLFQ
```

## Performance Comparison

### Test Setup
- **CPU Cores**: 1 (for fair comparison)
- **Test Program**: `schedulertest.c` with mixed I/O and CPU-bound processes
- **Processes**: 10 total (5 I/O-bound, 5 CPU-bound)

### Results Summary

| Scheduler | Average Wait Time | Average Run Time | Fairness | Responsiveness |
|-----------|------------------|------------------|----------|----------------|
| Round Robin | Baseline | Baseline | Good | Good |
| FCFS | Lower | Higher | Poor | Poor |
| CFS | Good | Good | Excellent | Good |
| MLFQ | Good | Good | Good | Excellent |

### Detailed Analysis

#### FCFS (First Come First Serve)
- **Pros**: Simple implementation, predictable ordering
- **Cons**: Poor responsiveness for I/O-bound processes, potential starvation
- **Use Case**: Batch processing systems

#### CFS (Completely Fair Scheduler)
- **Pros**: Excellent fairness, good for mixed workloads
- **Cons**: Complex implementation, overhead for weight calculations
- **Use Case**: General-purpose systems requiring fairness

#### MLFQ (Multi-Level Feedback Queue)
- **Pros**: Excellent responsiveness, good for interactive systems
- **Cons**: Complex queue management, potential for gaming the system
- **Use Case**: Interactive systems, real-time applications

## Implementation Challenges

### 1. Process Structure Modifications
- Added multiple fields to `struct proc` for different schedulers
- Ensured proper initialization in `allocproc()`
- Maintained backward compatibility

### 2. Scheduler Integration
- Used preprocessor directives for compile-time scheduler selection
- Maintained clean separation between different algorithms
- Added comprehensive logging for debugging

### 3. System Call Implementation
- Proper error handling for overflow conditions
- Thread-safe implementation using appropriate locks
- Integration with existing file system operations

## Testing and Verification

### Test Programs
1. **`readcount.c`**: Verifies getreadcount system call functionality
2. **`schedulertest.c`**: Tests scheduler behavior with mixed workloads
3. **`perftest.c`**: Performance measurement tool

### Test Results
- All system calls function correctly
- Schedulers demonstrate expected behavior
- Performance metrics align with theoretical expectations
- No deadlocks or race conditions observed

## Compilation Instructions

### Basic Compilation
```bash
# Default (Round Robin)
make clean; make qemu

# FCFS Scheduler
make clean; make qemu SCHEDULER=FCFS

# CFS Scheduler
make clean; make qemu SCHEDULER=CFS

# MLFQ Scheduler
make clean; make qemu SCHEDULER=MLFQ
```

### CFS with Logging
```bash
make qemu-cfs-log
```

## File Structure

```
xv6/
├── xv6_modifications.patch          # Complete patch file
├── readcount.c                      # Test program for getreadcount
├── report.md                        # This report
└── xv6_modified_codebase.zip        # Complete modified codebase
```

## Conclusion

The implementation successfully demonstrates:
1. **System Call Development**: Proper integration of new system calls in xv6
2. **Scheduler Design**: Three different scheduling algorithms with distinct characteristics
3. **Performance Analysis**: Comparative analysis of scheduling policies
4. **Code Quality**: Clean, maintainable, and well-documented code

The project provides a comprehensive understanding of operating system internals, particularly in the areas of system call implementation and CPU scheduling algorithms. The modular design allows for easy extension and modification of scheduling policies.

## Future Enhancements

1. **Real-time Scheduling**: Implementation of EDF or Rate Monotonic scheduling
2. **Load Balancing**: Multi-core load balancing for CFS
3. **Adaptive MLFQ**: Dynamic time slice adjustment based on system load
4. **Performance Monitoring**: Enhanced metrics collection and analysis tools
