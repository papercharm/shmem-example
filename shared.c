#include "shared.h"

#include <sys/mman.h>        /* Linux memory management */
#include <unistd.h>         
#include <sys/stat.h>        /* For mode constants */
#include <fcntl.h>           /* File modes */
#include "stdio.h"


/* 
    Creates and opens POSIX shared memory object.
    Returns handle.
    -1 if failed. Prints its own error.
*/
shmem_fd setup_shared_memory() {

    // We create and open shared memory segment.
    // Interface is file-like.
    // https://man7.org/linux/man-pages/man3/shm_open.3.html
    //
    shmem_fd fd = shm_open(
        SHMEM_NAME,                     // Segment name. Slash is mandatory
        O_CREAT | O_RDWR,               // File opening mode. Create, read-write.
        S_IRUSR | S_IWUSR               // Linux file access permission modes. Current user can read/write.  
    );

    // Checking for errors
    if (fd == -1) {
        perror("shm_open");
        return -1;
    }

    // We set up size of the segment.
    // https://man7.org/linux/man-pages/man3/ftruncate.3p.html
    //
    if (ftruncate(fd, sizeof(shared_struct)) != 0) {
        perror("ftruncate");
        return -1;
    }

    return fd;
}



/*
    Opens shared memory segment by name and returns file descriptor.
    -1 if failed.
*/
shmem_fd open_shared_memory() {
    // See setup_shared_memory()
    shmem_fd fd = shm_open(
        SHMEM_NAME,                     
         O_RDWR,            // Does not create the segment!
         S_IRUSR | S_IWUSR              
    );

    if (fd == -1) {
        perror("shm_open");
        return -1;
    }

    return fd;
}



/*
    Maps shared memory segment to virtual memory of the process.
    Returns structure pointer.
    -1 if failed. Prints its own error.
*/
shared_struct* map_shared_structure(shmem_fd fd) {
    // https://man7.org/linux/man-pages/man2/mmap.2.html
    //
    void* ptr = mmap(
        NULL,                       // We let the kernel to define the address
        sizeof(shared_struct),            // Map length
        PROT_READ | PROT_WRITE,     // Shared memory access mode for this process
        MAP_SHARED,                 // Changes made to the memory are visible to other processes,
                                    // as opposed to creating a private copy on change
        fd,                         // Segment hande
        0                           // Offset from start of the shared memory
    );    

    // Errors
    if (ptr == -1) {
        perror("mmap");
        return -1;
    }

    // Returning the structure pointer
    return (shared_struct*)ptr;
}



/* 
    Releases shared memory mapping.
    -1 if failed.
*/
int unmap_shared_structur(shared_struct* stc_ptr) {
    //https://man7.org/linux/man-pages/man2/mmap.2.html
    //
    if (munmap(stc_ptr, sizeof(shared_struct)) == -1) {
        perror("munmap");
        return -1;
    }

    return 0;
}



/* 
    Closes access to shared memory segment. 
*/
int close_shared_memory(shmem_fd fd) {
    //https://man7.org/linux/man-pages/man2/close.2.html
    //
    if (close(fd) == -1) {
        perror("close");
        return -1;
    }
}



/* 
    Releases shared memory segment to the system.
 */
int release_shared_memory() {
    //https://man7.org/linux/man-pages/man3/shm_unlink.3p.html
    //
    if (shm_unlink(SHMEM_NAME) == -1) {
        perror("shm_unlink");
        return -1;
    }
}