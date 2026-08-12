#ifndef SHMEM1_SHARED_H
#define SHMEM1_SHARED_H

#include <stdint.h>

/* ----------------------
    CONSTANTS
*  ----------------------/

/* 
    Alias for shared memory block file descriptor.
 */
typedef int shmem_fd; 

/*
    Shared memory segment name.
    Slash is mandatory.
*/
#define SHMEM_NAME "/shmem_experiment"

/** Data definitions */
#define SHM_TEXT_LINE_COUNT 8 // Number of lines of shared text
#define SHM_TEXT_LINE_LEN 96 // Length of a line in bytes



/* ----------------------
    SHARED
    DATA STRUCTURE
*  ----------------------/

/* 
    Structure of the shared memory segment.
    We store bit pattern and lines of text.
*/
typedef struct {
    uint64_t pattern;
    char text[SHM_TEXT_LINE_COUNT*SHM_TEXT_LINE_LEN];
} shared_struct;



/* ----------------------
    SHARED MEMORY 
    FUNCTIONS
*  ----------------------/

/* 
    Creates and opens POSIX shared memory object.
    Returns handle.
    -1 if failed. Prints its own error.
*/
shmem_fd setup_shared_memory();



/*
    Opens shared memory segment by name and returns file descriptor.
    -1 if failed.
*/
shmem_fd open_shared_memory();



/*
    Maps shared memory segment to virtual memory of the process.
    Returns structure pointer.
    -1 if failed. Prints its own error.
*/
shared_struct* map_shared_structure(shmem_fd fd);



/* 
    Releases shared memory mapping.
    -1 if failed.
*/
int unmap_shared_structur(shared_struct* shared);



/* 
    Closes access to shared memory segment. 
*/
int close_shared_memory(shmem_fd fd);



/* 
    Releases shared memory segment to the system.
 */
int release_shared_memory();



#endif