// shm_reader.c — Shared memory IPC: reader side (simulates the Android VM).
//
// Compile: make  (or: gcc -o shm_reader shm_reader.c -lrt -lpthread)
// Run:     ./shm_reader     (start this before or alongside shm_writer)

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>

#define SHM_NAME  "/vm_channel"
#define SEM_NAME  "/vm_ready"

// Must match the writer's definition exactly!
typedef struct {
    int   sequence;
    float temperature;
    char  message[128];
} SharedData;

int main(void)
{
    // Open the shared memory object the writer created
    int fd = shm_open(SHM_NAME, O_RDONLY, 0666);
    if (fd < 0) { perror("shm_open"); return 1; }

    // Map read-only (we are a consumer, not a producer)
    SharedData *data = mmap(NULL, sizeof(SharedData),
                            PROT_READ, MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) { perror("mmap"); return 1; }

    // Open the same semaphore
    sem_t *sem = sem_open(SEM_NAME, 0);
    if (sem == SEM_FAILED) { perror("sem_open"); return 1; }

    printf("Reader (Android VM): waiting for messages...\n");

    for (int i = 0; i < 5; i++) {
        // Block until the writer signals us
        sem_wait(sem);

        // Read the data
        printf("Reader: seq=%d  temp=%.1f C  msg=\"%s\"\n",
               data->sequence, data->temperature, data->message);
    }

    // Cleanup
    munmap(data, sizeof(SharedData));
    close(fd);
    sem_close(sem);

    // Clean up the kernel objects (do this once, after both sides are done)
    shm_unlink(SHM_NAME);
    sem_unlink(SEM_NAME);

    printf("Reader: done, shared memory cleaned up.\n");
    return 0;
}
