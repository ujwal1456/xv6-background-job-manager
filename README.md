# ⚙️ xv6 Background Job Control System

## 📖 Overview

This project enhances the xv6 teaching operating system by adding a complete background job control subsystem. It enables users to execute and manage processes independently of the terminal, similar to job control features found in Unix-like systems.

---

## 🚀 Features

* Execute processes in the background without blocking the shell
* Track job states (Running, Stopped, Exited)
* Pause and resume jobs dynamically
* Enable optional auto-restart for failed processes
* Manage multiple jobs simultaneously
* Full control over job lifecycle (start, stop, resume, kill)

---

## ⚡ Setup & Execution

### 🔧 Build the system

```bash
make clean
make
```

### ▶️ Run xv6

```bash
make qemu-nox
```

---

## 🧑‍💻 Command Reference

| Command                     | Description                           |
| --------------------------- | ------------------------------------- |
| `runbg <program> [args]`    | Start a program as a background job   |
| `runbg -r <program> [args]` | Start a job with auto-restart enabled |
| `jobs`                      | Show all background jobs with status  |
| `jobctl stop <pid>`         | Pause a running job                   |
| `jobctl resume <pid>`       | Resume a stopped job                  |
| `jobctl kill <pid>`         | Terminate a job                       |
| `jobctl enable <pid>`       | Enable auto-restart for a job         |
| `jobctl disable <pid>`      | Disable auto-restart for a job        |

---

## 🧪 Example Usage

```bash
$ runbg testbg 400
[Started] PID=5 (AutoRestart: OFF)

$ jobs
PID    STATE      AUTO   RESTARTS   NAME
5      running    0      0          testbg

$ jobctl stop 5
Process paused

$ jobctl resume 5
Process resumed
```

---

## 🏗️ Architecture Overview

```
User Commands (runbg / jobs / jobctl)
                ↓
System Call Interface
                ↓
Kernel-Level Logic (proc.c)
                ↓
Scheduler (controls execution flow)
```

---

## 🔧 System-Level Enhancements

### Kernel Changes

* Extended process structure to include job metadata
* Introduced job state tracking mechanism
* Implemented control logic for job lifecycle management

### System Calls Added

* `setbg()` – Mark process as background job
* `getjobs()` – Retrieve job information
* `stopjob()` – Pause execution
* `resumejob()` – Resume execution
* `setautostart()` – Toggle auto-restart

---

## 📂 Key Files Modified

| File                    | Purpose                  |
| ----------------------- | ------------------------ |
| `proc.h`                | Added job-related fields |
| `proc.c`                | Core job control logic   |
| `syscall.h / syscall.c` | System call definitions  |
| `sysproc.c`             | System call handlers     |
| `user.h / usys.S`       | User-space interfaces    |
| `runbg.c`               | Background job launcher  |
| `jobs.c`                | Job monitoring utility   |
| `jobctl.c`              | Job control interface    |

---

## 👨‍💻 My Contribution

* Designed and implemented user-space command-line utilities (`runbg`, `jobs`, `jobctl`) to interact with kernel-level job management
* Developed process execution workflow using `fork()` and `exec()` to support non-blocking background jobs
* Integrated user commands with custom system calls for seamless kernel communication
* Built structured output formatting for job monitoring and status tracking
* Collaborated in debugging and validating interactions between scheduler, system calls, and user programs

---

## 🧠 Key Learnings

* Practical understanding of process lifecycle management
* Implementation of system calls and kernel-user communication
* Scheduler behavior and execution control
* Synchronization using locks in OS-level programming
* Designing modular and extensible system components

---

## 📌 Summary

This project demonstrates hands-on experience with operating system internals, including kernel modification, process control, and system-level programming using C.
