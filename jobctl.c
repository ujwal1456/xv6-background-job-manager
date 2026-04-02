#include "types.h"
#include "stat.h"
#include "user.h"

// Control background jobs
// Usage: 
//   jobctl enable <pid>   - Enable auto-restart for a job
//   jobctl disable <pid>  - Disable auto-restart for a job
//   jobctl kill <pid>     - Kill a background job

void
print_usage(void)
{
  printf(2, "Usage: jobctl <command> <pid>\n");
  printf(2, "Commands:\n");
  printf(2, "  enable <pid>   - Enable auto-restart for job\n");
  printf(2, "  disable <pid>  - Disable auto-restart for job\n");
  printf(2, "  kill <pid>     - Kill background job\n");
  printf(2, "  stop <pid>     - Pause/stop a background job\n");
  printf(2, "  resume <pid>   - Resume a stopped background job\n");
}

int
str_equal(char *s1, char *s2)
{
  while(*s1 && *s2 && *s1 == *s2){
    s1++;
    s2++;
  }
  return *s1 == *s2;
}

int
main(int argc, char *argv[])
{
  int pid;
  
  if(argc != 3){
    print_usage();
    exit();
  }
  
  pid = atoi(argv[2]);
  if(pid <= 0){
    printf(2, "jobctl: invalid pid\n");
    exit();
  }
  
  if(str_equal(argv[1], "enable")){
    if(setautostart(pid, 1) < 0){
      printf(2, "jobctl: failed to enable auto-restart for pid %d\n", pid);
      printf(2, "  (job may not exist or not be a background job)\n");
      exit();
    }
    printf(1, "Auto-restart enabled for job %d\n", pid);
  }
  else if(str_equal(argv[1], "disable")){
    if(setautostart(pid, 0) < 0){
      printf(2, "jobctl: failed to disable auto-restart for pid %d\n", pid);
      printf(2, "  (job may not exist or not be a background job)\n");
      exit();
    }
    printf(1, "Auto-restart disabled for job %d\n", pid);
  }
  else if(str_equal(argv[1], "kill")){
    if(kill(pid) < 0){
      printf(2, "jobctl: failed to kill job %d\n", pid);
      exit();
    }
    printf(1, "Job %d killed\n", pid);
  }
  else if(str_equal(argv[1], "stop")){
    if(stopjob(pid) < 0){
      printf(2, "jobctl: failed to stop job %d\n", pid);
      printf(2, "  (job may not exist, not be a background job, or not be running)\n");
      exit();
    }
    printf(1, "Job %d paused\n", pid);
  }
  else if(str_equal(argv[1], "resume")){
    if(resumejob(pid) < 0){
      printf(2, "jobctl: failed to resume job %d\n", pid);
      printf(2, "  (job may not exist, not be a background job, or not be stopped)\n");
      exit();
    }
    printf(1, "Job %d resumed\n", pid);
  }
  else{
    printf(2, "jobctl: unknown command '%s'\n", argv[1]);
    print_usage();
    exit();
  }
  
  exit();
}
