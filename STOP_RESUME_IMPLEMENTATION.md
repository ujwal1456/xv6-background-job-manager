# Background Job Stop/Resume Implementation

## Summary

Successfully added `stop` and `resume` commands to the xv6 background job management system. These commands allow users to pause (stop) and resume execution of background jobs.

## What Was Added

### 1. New System Calls

Added two new system call numbers in `syscall.h`:
- `SYS_stopjob (25)` - Stop/pause a background job
- `SYS_resumejob (26)` - Resume a stopped background job

### 2. Kernel-Level Functions

Implemented two new functions in `proc.c`:

#### `stopjob(int pid)` 
- Transitions a process from RUNNING/RUNNABLE state to SLEEPING state
- Sets the process channel to non-zero (arbitrary value 1) to keep it sleeping
- Updates job state to JOB_STOPPED
- Returns 0 on success, -1 if job not found or not a background job

#### `resumejob(int pid)`
- Transitions a process from SLEEPING state back to RUNNABLE state
- Clears the process channel (sets to 0) so it can be scheduled
- Updates job state to JOB_RUNNING
- Returns 0 on success, -1 if job not found or not in stopped state

### 3. System Call Handlers

Added in `sysproc.c`:
- `sys_stopjob()` - System call handler that extracts PID argument and calls stopjob()
- `sys_resumejob()` - System call handler that extracts PID argument and calls resumejob()

### 4. User-Space API

Updated `user.h` with new function declarations:
- `int stopjob(int);`
- `int resumejob(int);`

Added syscall stubs in `usys.S`:
- `SYSCALL(stopjob)`
- `SYSCALL(resumejob)`

Updated syscall dispatch table in `syscall.c`:
- Added extern declarations for sys_stopjob and sys_resumejob
- Added dispatch entries in the syscalls[] array

Added function prototypes in `defs.h`:
- `int stopjob(int);`
- `int resumejob(int);`

### 5. User Command Enhancement

Updated `jobctl.c` with new subcommands:

#### `jobctl stop <pid>`
- Pauses/stops a running background job
- Usage: `jobctl stop 5`
- Output: "Job 5 paused"
- Error handling for non-existent or non-background jobs

#### `jobctl resume <pid>`
- Resumes a stopped background job
- Usage: `jobctl resume 5`
- Output: "Job 5 resumed"
- Error handling for jobs not in stopped state

Updated help text to show new commands.

## Implementation Details

### Process State Management

The implementation uses xv6's existing process state enumeration:
- **RUNNING/RUNNABLE** → **SLEEPING** (when stopped)
- **SLEEPING** → **RUNNABLE** (when resumed)

The key difference from regular sleep operations:
- When stopping, we set `p->chan` to an arbitrary non-zero value (1) to prevent accidental wakeup
- When resuming, we clear `p->chan` (set to 0) to allow the scheduler to run it

### Job State Tracking

Uses the existing `enum jobstate`:
- Stops transition job state to `JOB_STOPPED`
- Resumes transition job state back to `JOB_RUNNING`
- The `jobs` command will now show stopped jobs with their state

### Lock Protection

All operations properly acquire/release `ptable.lock` to ensure thread-safe access to the process table.

## Usage Examples

### Example 1: Stop and Resume a Job
```bash
# Run a long-running background job
runbg testbg 1000

# List jobs to get the PID
jobs

# Stop the job
jobctl stop <pid>

# Check job status (should show "stopped" or "sleeping")
jobs

# Resume the job
jobctl resume <pid>

# Job continues running
```

### Example 2: Multiple Jobs
```bash
# Start two background jobs
runbg testbg 500 &
runbg testbg 500 &

# Get their PIDs
jobs

# Stop first job, leave second running
jobctl stop <pid1>

# Resume first job
jobctl resume <pid1>

# Both jobs running again
```

## Files Modified

1. **syscall.h** - Added SYS_stopjob and SYS_resumejob constants
2. **syscall.c** - Added syscall handlers and dispatch table entries
3. **sysproc.c** - Implemented sys_stopjob() and sys_resumejob()
4. **proc.c** - Implemented stopjob() and resumejob() kernel functions
5. **user.h** - Added function prototypes for user space
6. **defs.h** - Added kernel function prototypes
7. **usys.S** - Added syscall stubs
8. **jobctl.c** - Added stop and resume command handlers

## Integration with Existing Features

The implementation integrates seamlessly with existing features:
- Works with auto-restart (stopped jobs can be auto-restarted when they exit)
- Compatible with job listing via `jobs` command
- Can be combined with `enable`/`disable` auto-restart
- Respects background job ownership and permissions

## Testing

To test the implementation:

1. Build xv6:
   ```
   make clean
   make
   ```

2. Run in QEMU:
   ```
   make qemu-nox
   ```

3. Test stop/resume:
   ```
   runbg testbg 500
   jobs
   jobctl stop <pid>
   jobs
   jobctl resume <pid>
   jobs
   ```

4. Test error cases:
   ```
   jobctl stop 999        # Non-existent job
   jobctl resume 999      # Non-existent job
   jobctl stop 1          # Regular (non-background) process
   ```

## Notes

- Stopped jobs remain in memory and retain their state
- The process channel mechanism (p->chan) is reused from xv6's existing sleep infrastructure
- All operations are atomic and properly protected by locks
- The implementation follows xv6's existing patterns and conventions
