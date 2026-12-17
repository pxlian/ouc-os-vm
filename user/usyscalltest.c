#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "kernel/usyscall.h"

int
main(void)
{
  int pid1 = getpid();
  int pid2 = ugetpid();
  printf("===OUC=== C1: USYSCALL ===\n");
  printf("getpid()  : %d\n", pid1);
  printf("ugetpid() : %d\n", pid2);

  if(pid1 != pid2){
    printf("USYSCALL TEST FAILED\n");
    exit(1);
  }

  // A child gets its own PID page. A user store must fault.
  int child = fork();
  if(child == 0){
    if(ugetpid() != getpid() || ugetpid() == pid1)
      exit(1);
    ((volatile struct usyscall *)USYSCALL)->pid = 0;
    exit(2);
  }
  int status;
  if(child < 0 || wait(&status) != child || status != -1 || ugetpid() != pid1){
    printf("USYSCALL TEST FAILED: fork or write protection\n");
    exit(1);
  }
  printf("USYSCALL TEST PASSED\n");
  exit(0);
}
