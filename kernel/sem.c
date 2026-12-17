#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"

struct sem
{
    struct spinlock lock; // Protects this semaphore's value
    int value;            // Number of resources available
    int used;             // Is this slot currently allocated?
};
struct sem sems[MAX_SEMS];
struct spinlock sem_array_lock; // Protects allocation/deallocation

void seminit(void)
{
    initlock(&sem_array_lock, "sem_array_lock");
    for (int i = 0; i < MAX_SEMS; i++)
    {
        initlock(&sems[i].lock, "sem_lock");
        sems[i].used = 0;
    }
}

int sem_create(int init_value)
{
    acquire(&sem_array_lock);
    for (int i = 0; i < MAX_SEMS; i++)
    {
        if (!sems[i].used)
        {
            sems[i].used = 1;
            sems[i].value = init_value;
            release(&sem_array_lock);
            return i;
        }
    }
    release(&sem_array_lock);
    return -1;
}

int sem_free(int id)
{
    if (id < 0 || id >= MAX_SEMS || sems[id].used != 1)
    {
        return -1;
    }
    acquire(&sem_array_lock);
    acquire(&sems[id].lock);
    sems[id].used = 0;
    release(&sems[id].lock);
    release(&sem_array_lock);
    return 0;
}

int sem_down(int id)
{
    if (id < 0 || id >= MAX_SEMS || sems[id].used != 1)
    {
        return -1;
    }
    acquire(&sems[id].lock);
    while (sems[id].value <= 0)
    {
        sleep(&sems[id], &sems[id].lock);
    }
    sems[id].value--;
    release(&sems[id].lock);
    return 0;
}
int sem_up(int id)
{
    if (id < 0 || id >= MAX_SEMS || sems[id].used != 1)
    {
        return -1;
    }
    acquire(&sems[id].lock);
    sems[id].value++;
    wakeup(&sems[id]);
    release(&sems[id].lock);
    return 0;
}

uint64 sys_sem_create(void)
{
    int init_value;
    argint(0, &init_value);
    return sem_create(init_value);
}
uint64 sys_sem_free(void)
{
    int init_value;
    argint(0, &init_value);
    return sem_free(init_value);
}
uint64 sys_sem_down(void)
{
    int init_value;
    argint(0, &init_value);
    return sem_down(init_value);
}
uint64 sys_sem_up(void)
{
    int init_value;
    argint(0, &init_value);
    return sem_up(init_value);
}