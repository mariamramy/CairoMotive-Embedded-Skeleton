// shm_writer.c — Shared memory IPC: writer side (simulates the Linux VM).
//
// Shared memory is the fastest IPC mechanism because there is no copying:
// both processes literally read/write the same physical RAM.
// On a real hypervisor, this works across VMs using a "grant table"
// (Xen) or IVSHMEM (KVM).
//
// Compile: make  (or: gcc -o shm_writer shm_writer.c -lrt -lpthread)
// Run:     ./shm_writer     (then run shm_reader in another terminal)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>       // mmap, munmap
#include <sys/stat.h>
#include <semaphore.h>      // sem_open, sem_post

#define SHM_NAME  "/vm_channel"     // shared memory object name
#define SEM_NAME  "/vm_ready"       // semaphore: signals that data is ready
#define BUF_SIZE  256

// Layout of our shared memory region.
// Both writer and reader must agree on this struct!
typedef struct {
    int   sequence;         // message counter
    float temperature;      // sensor value from the Linux VM
    char  message[128];     // human-readable payload
} SharedData;

int main(void)
{
    // Step 1: create the shared memory object
    //   O_CREAT | O_RDWR  = create if not exists, open read-write
    //   0666              = permissions
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd < 0) { perror("shm_open"); return 1; }

    // Step 2: set its size
    if (ftruncate(fd, sizeof(SharedData)) < 0) {
        perror("ftruncate"); return 1;
    }

    // Step 3: map into our address space
    //   PROT_READ | PROT_WRITE = we can read and write it
    //   MAP_SHARED             = changes are visible to other processes
    SharedData *data = mmap(NULL, sizeof(SharedData),
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) { perror("mmap"); return 1; }

    // Step 4: create a semaphore to synchronise with the reader
    sem_t *sem = sem_open(SEM_NAME, O_CREAT, 0666, 0 /*initial value = 0 = locked*/);
    if (sem == SEM_FAILED) { perror("sem_open"); return 1; }

    printf("Writer: sending 5 messages...\n");

    for (int i = 0; i < 5; i++) {
        // Write the data (writer owns it right now — no lock needed in this simple demo)
        data->sequence    = i;
        data->temperature = 20.0f + i * 5.0f;
        snprintf(data->message, sizeof(data->message),
                 "Hello from Linux VM! Reading #%d, temp=%.1f C",
                 i, data->temperature);

        printf("Writer: posted message %d\n", i);

        // Signal the reader that new data is available
        sem_post(sem);

        sleep(1);
    }

    // Cleanup
    munmap(data, sizeof(SharedData));
    close(fd);
    sem_close(sem);

    printf("Writer: done. Run 'shm_unlink %s' to remove the object.\n", SHM_NAME);
    return 0;
}
