# Background Job Manager + Process Daemon System for xv6

## Overview

This project implements a comprehensive background job management system for xv6,
similar to Linux's systemd + jobs + nohup features. It allows processes to run in
the background, be monitored, and automatically restarted if they crash.

## Features Implemented

1. **Background Job Execution** - Run processes in the background
2. **Job Tracking** - Monitor state: running, sleeping, exited
3. **Auto-Restart** - Daemon supervisor that automatically restarts crashed jobs
4. **Job Control** - Enable/disable auto-restart, kill jobs, list all jobs

## New System Calls

1. `setbg(pid, auto_restart)` - Mark a process as background job
2. `getjobs(buffer, size)` - Get information about all background jobs
3. `setautostart(pid, enable)` - Enable/disable auto-restart for a job

## New User Commands

1. **runbg** - Run a command in the background
   - `runbg command [args...]` - Run without auto-restart
   - `runbg -r command [args...]` - Run with auto-restart enabled

2. **jobs** - List all background jobs
   - Shows: PID, State, Auto-restart flag, Restart count, Name

3. **jobctl** - Control background jobs
   - `jobctl enable <pid>` - Enable auto-restart
   - `jobctl disable <pid>` - Disable auto-restart  
   - `jobctl kill <pid>` - Kill a background job

4. **testbg** - Test program for demonstrating background jobs
   - `testbg [iterations] [c]` - Run test, optionally crash

## Modified Files

### Kernel Files
- `proc.h` - Added job management fields to proc structure
- `proc.c` - Added job management functions and scheduler modifications
- `syscall.h` - Added new system call numbers
- `syscall.c` - Added new system call handlers
- `sysproc.c` - Implemented system call functions
- `usys.S` - Added system call stubs
- `defs.h` - Added function prototypes
- `user.h` - Added user-space system call prototypes

### User Programs
- `runbg.c` - Background job launcher
- `jobs.c` - Job listing utility
- `jobctl.c` - Job control utility
- `testbg.c` - Test program

### Build System
- `Makefile` - Added new user programs to UPROGS

## How It Works

1. **Job Creation**: When `runbg` is executed, it forks and calls `setbg()` to mark
   the child process as a background job.

2. **Job Tracking**: The kernel maintains job state in the process table, tracking
   whether jobs are running, sleeping, or have exited.

3. **Auto-Restart**: When a background job with auto-restart enabled exits or crashes,
   the scheduler detects this and increments the restart counter. The job is marked
   as exited but can be restarted.

4. **Job Monitoring**: The `jobs` command calls `getjobs()` to retrieve information
   about all background jobs from the kernel.

5. **Job Control**: `jobctl` allows users to enable/disable auto-restart or kill jobs.

## Building and Running

1. Build xv6:
   ```
   make clean
   make
   ```

2. Run xv6 in QEMU:
   ```
   make qemu-nox
   ```

## Demo Commands

Once xv6 boots, try these commands:

### Basic Background Job
```
runbg testbg 50
jobs
```

### Background Job with Auto-Restart
```
runbg -r testbg 30
jobs
sleep 400
jobs
```

### Job Control
```
runbg -r testbg 100
jobs
jobctl disable <pid>
jobs
jobctl enable <pid>
jobs
jobctl kill <pid>
jobs
```

### Multiple Background Jobs
```
runbg testbg 50
runbg -r testbg 50
runbg testbg 50
jobs
```

### Crashing Job with Auto-Restart
```
runbg -r testbg 20 c
sleep 300
jobs
```
(The 'c' flag causes testbg to crash, demonstrating auto-restart)

## Technical Details

### Process Structure Extensions

Each process now has these additional fields:
- `is_background` - Flag indicating background job
- `auto_restart` - Flag for auto-restart capability
- `jobstate` - Current job state (running/stopped/exited)
- `exit_status` - Exit code when terminated
- `start_time` - Timestamp of job start
- `restart_count` - Number of times restarted
- `cmdline` - Command line for restart (reserved for future use)

### Scheduler Modifications

The scheduler now:
1. Checks for zombie background jobs that need restarting
2. Updates job state when running background processes
3. Tracks restart counts

## Learning Outcomes

This project demonstrates:
- Process table manipulation and management
- System call implementation end-to-end
- Process lifecycle management (fork, exec, exit, wait)
- Scheduler modifications
- Inter-process communication via kernel
- User-space utility development
- Build system integration

## Limitations and Future Enhancements

1. **Command Persistence**: Currently, command lines aren't saved for restart
2. **Signal Handling**: Could add SIGSTOP/SIGCONT support
3. **Process Groups**: Could implement job groups
4. **Advanced Restart Policies**: Exponential backoff, max restart limits
5. **Job Dependencies**: Start jobs based on other job states
6. **Log Management**: Redirect output to log files
7. **Job Priorities**: Different scheduling priorities for background jobs

## Author
xv6 Background Job Manager Project
