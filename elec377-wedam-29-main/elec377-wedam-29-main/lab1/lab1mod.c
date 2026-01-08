#include <linux/version.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/ktime.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/cred.h>
#include <linux/uidgid.h>

static struct proc_dir_entry *proc_entry;


#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,6,0)
#define HAVE_PROC_OPS
#endif

static int lab1_show(struct seq_file *m, void *v) {
  /* some code here */

  seq_printf(m, "Current Process PCB Information\n ");

  //make a task struct

  struct task_struct *tsk = current;

  const struct cred *cred = current->cred; 


  kuid_t uid = cred->uid;
  uid_t uidval = uid.val;  // real uid

  kuid_t euid = cred->euid;
  uid_t euidval = euid.val;  // effective uid

  kuid_t suid = cred->suid;
  uid_t suidval = suid.val;  // saved uid

  kgid_t gid = cred->gid;
  gid_t gidval = gid.val; // real gid

  kgid_t egid = cred->egid;
  gid_t egidval = egid.val; // effective gid

  kgid_t sgid = cred->sgid;
  gid_t sgidval = sgid.val; // saved gid

 
  // uid_t suid = cred->suid->val;
  // uid_t euid = cred->euid->val;

  // gid_t gid = cred->gid->val;
  // gid_t sgid = cred->gid->val;
  // gid_t egid = cred->egid->val;
  

  char name[16];
  strncpy(name, current->comm, 16);
  seq_printf(m,"Name = %s \n", name);

  pid_t ppid = task_ppid_nr(current);
  pid_t pid = task_pid_nr(current);

  seq_printf(m,"PID: %d \n", pid);
  seq_printf(m, "PPID: %d \n", ppid);

  if (current->state == TASK_RUNNING){
    seq_printf(m, "State = Running\n");
  }
  else if (current->state == TASK_INTERRUPTIBLE || current->state == TASK_UNINTERRUPTIBLE){
    seq_printf(m, "State = Waiting\n");
  }
  else {
    seq_printf(m, "State = Stopped\n");
  }
  
  seq_printf(m,"Real UID: %d\n", uidval);
  seq_printf(m,"Effective UID: %d\n", euidval);
  seq_printf(m,"Saved UID: %d\n", suidval);
  seq_printf(m,"Real GID: %d\n", gidval);
  seq_printf(m,"Effective GID: %d\n", egidval);
  seq_printf(m,"Saved GID: %d\n", sgidval);

  return 0;
}

static int lab1_open(struct inode *inode, struct  file *file) {
  return single_open(file, lab1_show, NULL);
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops lab1_fops = {
  /* operation mapping */
  .proc_open = lab1_open,
  .proc_read = seq_read,
  .proc_lseek = seq_lseek,
  .proc_release = single_release,
};
#else
static const struct file_operations lab1_fops = {
  /* operation mapping */
  .owner = THIS_MODULE,
  .open = lab1_open,
  .read = seq_read,
  .llseek = seq_lseek,
  .release = single_release,
};
#endif

static int __init lab1_init(void) {
  /* create proc entry */
  proc_entry = proc_create("lab1", 0, NULL, &lab1_fops);

  if (proc_entry == NULL){
    return -ENOMEM;
  }

  printk(KERN_INFO "lab1mod in\n");
  return 0;
}

static void __exit lab1_exit(void) {
  /* remove proc entry */
  remove_proc_entry("lab1", NULL);
  printk(KERN_INFO "lab1mod out\n");
}

MODULE_LICENSE("GPL");
module_init(lab1_init);
module_exit(lab1_exit);
