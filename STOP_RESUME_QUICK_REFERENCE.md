# Quick Reference: jobctl stop/resume Commands

## Command Syntax

```bash
jobctl stop <pid>      # Pause a running background job
jobctl resume <pid>    # Resume a stopped background job
```

## Examples

### Stop a Background Job
```bash
$ runbg testbg 1000
$ jobs
PID    STATE      AUTO  RESTARTS  NAME
-----  ---------  ----  --------  ----------------
5      running    0     0         testbg

$ jobctl stop 5
Job 5 paused

$ jobs
PID    STATE      AUTO  RESTARTS  NAME
-----  ---------  ----  --------  ----------------
5      sleeping   0     0         testbg
```

### Resume a Stopped Job
```bash
$ jobctl resume 5
Job 5 resumed

$ jobs
PID    STATE      AUTO  RESTARTS  NAME
-----  ---------  ----  --------  ----------------
5      running    0     0         testbg
```

## Complete Job Control Workflow

```bash
# 1. Start a background job
$ runbg testbg 500

# 2. List jobs to see status
$ jobs

# 3. Enable auto-restart if desired
$ jobctl enable <pid>

# 4. Pause the job
$ jobctl stop <pid>

# 5. Check status (job is now sleeping)
$ jobs

# 6. Resume the job
$ jobctl resume <pid>

# 7. Job continues running
$ jobs

# 8. When done, kill the job
$ jobctl kill <pid>
```

## State Transitions

```
RUNNING/RUNNABLE  -- stop -->   SLEEPING (JOB_STOPPED)
SLEEPING          -- resume -->  RUNNABLE (JOB_RUNNING)
```

## Error Messages

| Error | Cause | Solution |
|-------|-------|----------|
| `failed to stop job <pid>` | Job doesn't exist, not a background job, or already stopped | Verify PID with `jobs` command |
| `failed to resume job <pid>` | Job doesn't exist, not a background job, or not stopped | Verify job state with `jobs` command |
| `invalid pid` | PID is 0 or negative | Provide a valid positive PID |

## Implementation Details

### What Happens When You Stop a Job
1. Process state changes from RUNNING/RUNNABLE to SLEEPING
2. Process channel is set to keep it asleep (value 1)
3. Job state changes to JOB_STOPPED
4. Scheduler will not run this process
5. Memory and resources are retained

### What Happens When You Resume a Job
1. Process state changes from SLEEPING to RUNNABLE
2. Process channel is cleared (set to 0)
3. Job state changes to JOB_RUNNING
4. Scheduler can now run this process
5. Process execution resumes from where it stopped

## Compatible Commands

- `jobs` - Shows all background jobs including their state (stopped vs running)
- `jobctl enable <pid>` - Enable auto-restart for a job (works even when stopped)
- `jobctl disable <pid>` - Disable auto-restart for a job
- `jobctl kill <pid>` - Kill a job (works even when stopped)
- `runbg` - Create new background jobs

## Notes

- Stopped jobs continue to use memory
- You cannot stop a job that's already stopped (it returns 0 for idempotency)
- You cannot resume a job that's already running (it returns 0 for idempotency)
- All operations are atomic and thread-safe
- Stopping/resuming works with all background job features including auto-restart
