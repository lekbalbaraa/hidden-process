 // File: magic_hat_linux.c
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/string.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Hide homework processes from /proc");

// Store hidden PID
static pid_t hidden_pid = 0;

// Function called when /proc/magic_proc is read
static int magic_proc_show(struct seq_file *m, void *v)
{
    struct task_struct *task;
    
    seq_puts(m, "=== Process List (hides 'homework') ===\n");
    seq_puts(m, "PID\tNAME\n");
    
    // Loop through all processes (like Windows NtQuerySystemInformation)
    for_each_process(task) {
        // Skip init process (PID 1)
        if (task->pid == 1) {
            seq_printf(m, "%d\t%s\n", task->pid, task->comm);
            continue;
        }
        
        // Check if process name contains "homework"
        // Like Windows: wcsstr(processName, L"homework.exe")
        if (strstr(task->comm, "homework") != NULL) {
            // Hide this process (store PID but don't show)
            hidden_pid = task->pid;
            continue;
        }
        
        // Show other processes
        seq_printf(m, "%d\t%s\n", task->pid, task->comm);
    }
    
    if (hidden_pid) {
        seq_printf(m, "\n[Note: Hiding process '%d' (homework)]\n", hidden_pid);
    }
    
    return 0;
}

// When /proc/magic_proc is opened
static int magic_proc_open(struct inode *inode, struct file *file)
{
    return single_open(file, magic_proc_show, NULL);
}

// File operations (like Windows HANDLE operations)
static const struct proc_ops magic_proc_fops = {
    .proc_open = magic_proc_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

// Module initialization (like DllMain with DLL_PROCESS_ATTACH)
static int __init magic_hat_init(void)
{
    printk(KERN_INFO "Homework hider: Module loaded (like DLL injected)\n");
    printk(KERN_INFO "Homework hider: Hiding 'homework' processes\n");
    
    // Create /proc/magic_proc file
    // Like Windows hook, but creates new file instead of hooking existing
    proc_create("magic_proc", 0644, NULL, &magic_proc_fops);
    
    return 0;
}

// Module cleanup (like DllMain with DLL_PROCESS_DETACH)
static void __exit magic_hat_exit(void)
{
    remove_proc_entry("magic_proc", NULL);
    printk(KERN_INFO "Homework hider: Module unloaded\n");
}

// Like Windows' DllMain entry points
module_init(magic_hat_init);
module_exit(magic_hat_exit);