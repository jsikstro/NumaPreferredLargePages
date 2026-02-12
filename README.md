
# Short POC that numa_set_preferred works for faulting in large pages 

```bash
$ gcc -lnuma main.c
$ ./a.out 0
# Another terminal
$ cat /proc/$(pidof a.out)/numa_maps | grep myheap
7f0511000000 local file=/memfd:myheap\040(deleted) huge dirty=1 N0=1 kernelpagesize_kB=2048

$ ./a.out 1
# Another terminal
$ cat /proc/$(pidof a.out)/numa_maps | grep myheap
7f879b000000 local file=/memfd:myheap\040(deleted) huge dirty=1 N1=1 kernelpagesize_kB=2048
```

# System

```
$ numactl --hardware
available: 2 nodes (0-1)
node 0 cpus: 0 1 2 3 4 5 6 7 16 17 18 19 20 21 22 23
node 0 size: 128603 MB
node 0 free: 104713 MB
node 1 cpus: 8 9 10 11 12 13 14 15 24 25 26 27 28 29 30 31
node 1 size: 129309 MB
node 1 free: 100994 MB
node distances:
node     0    1
   0:   10   20
   1:   20   10

$ uname -a
Linux 6.12.0-105.51.5.el9uek.x86_64 #1 SMP PREEMPT_DYNAMIC Tue Oct 14 19:55:41 PDT 2025 x86_64 x86_64 x86_64 GNU/Linux
```
