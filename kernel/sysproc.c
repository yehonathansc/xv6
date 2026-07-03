#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  backtrace();
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_sigalarm(void)
{
  int n;
  argint(0, &n);
  uint ticks_per_call = (uint) n;
  uint64 handler_addr;
  argaddr(1, &handler_addr);
  uint64 handler = handler_addr;
  if (ticks_per_call == 0 && handler_addr == 0) {
    if (myproc()->alarm_config != 0) kfree(myproc()->alarm_config);
    myproc()->alarm_config = 0; // remove configuration if (0,0) as args
  } else {
    struct alarm_config * alarm_config = kalloc();
    alarm_config->handler = handler;
    alarm_config->ticks = ticks_per_call;
    alarm_config->ticks_at_last_alarm = sys_uptime();
    alarm_config->saved_trapframe = 0;
    myproc()->alarm_config = alarm_config;
  }
  return 0;
}

uint64
sys_sigreturn(void)
{
  struct proc * p = myproc();
  if (p->alarm_config != 0 && p->alarm_config->saved_trapframe != 0) {
    * p->trapframe = * p->alarm_config->saved_trapframe;
    kfree(p->alarm_config->saved_trapframe);
    p->alarm_config->saved_trapframe = 0;
    return p->trapframe->a0;
  }
  return 0;
}
