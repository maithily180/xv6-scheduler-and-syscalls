## xv6 Operating System Modifications

### Overview
Modifications to the xv6 operating system including:
- Custom system call implementation
- Multiple scheduling algorithms (FCFS, CFS, MLFQ)
- Performance analysis and comparison

### Implemented Features

#### Part A: Basic System Call (20 marks)
- **getreadcount()**: Tracks total bytes read by read() syscall
- **readcount.c**: User program for testing the system call

#### Part B: Completely Fair Scheduler (100 marks)
- **Priority Support**: Nice value-based process prioritization
- **Virtual Runtime Tracking**: CPU time normalization
- **CFS Scheduling**: Fair CPU time distribution
- **Time Slice Calculation**: Dynamic time slice allocation

#### Part C: Additional Schedulers (40 marks)
- **First Come First Serve (FCFS)**: Process creation time-based scheduling
- **Multi-Level Feedback Queue (MLFQ)**: Bonus implementation

### Compilation and Usage

#### Prerequisites
- xv6 development environment
- QEMU emulator

#### Setup and Compilation
```bash
# Navigate to xv6 directory
cd xv6/

# Extract the modified xv6 codebase
unzip xv6_modified_codebase.zip

# Navigate into the extracted xv6 directory
cd xv6-riscv/

# Clean and compile with specific scheduler
make clean
make qemu SCHEDULER=CFS      # Completely Fair Scheduler
make qemu SCHEDULER=FCFS     # First Come First Serve
make qemu                    # Default Round Robin

# Test the readcount system call
make qemu
# In xv6 shell:
$ readcount
```

#### Testing
```bash
# Run scheduler test for performance comparison
$ schedulertest
```

### Report
See `xv6/report.md` for detailed implementation analysis and performance comparisons.

---
