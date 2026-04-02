#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// Set a process as a background job
// Args: pid, auto_restart (0 or 1)
int
sys_setbg(void)
{
  int pid, auto_restart;
  
  if(argint(0, &pid) < 0)
    return -1;
  if(argint(1, &auto_restart) < 0)
    return -1;
    
  return setbackground(pid, auto_restart);
}

// Get information about all background jobs
// Args: buffer pointer, buffer size
int
sys_getjobs(void)
{
  char *buf;
  int size;
  
  if(argint(1, &size) < 0)
    return -1;
  if(argptr(0, &buf, size) < 0)
    return -1;
    
  return getjobsinfo(buf, size);
}

// Enable or disable auto-restart for a job
// Args: pid, enable (0 or 1)
int
sys_setautostart(void)
{
  int pid, enable;
  
  if(argint(0, &pid) < 0)
    return -1;
  if(argint(1, &enable) < 0)
    return -1;
    
  return setautorestartproc(pid, enable);
}

// Stop a background job (pause execution)
int
sys_stopjob(void)
{
  int pid;
  
  if(argint(0, &pid) < 0)
    return -1;
    
  return stopjob(pid);
}

// Resume a stopped background job
int
sys_resumejob(void)
{
  int pid;
  
  if(argint(0, &pid) < 0)
    return -1;
    
  return resumejob(pid);
}
