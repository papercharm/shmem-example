
#define _POSIX_C_SOURCE 200809L     // Enables POSIX signals support
#include <signal.h>

#include <time.h>

#include <stdio.h>
#include <sys/random.h>
#include "shared.h"
#include "book.h"

#define BOOK_FNAME "alice.txt"


/* ------------
    SIGNALS
    HANDLING
   ------------ */

static volatile sig_atomic_t running = 0;

/*
    Handles system signals - interrupt and termination.
*/
static void handle_stop_signal(int signal_number) {
    running = 0;    
}



/* 
    Registering handlers for system signals.
*/
static int install_signal_handlers() {
    // Signal handler description
    struct sigaction action = {0};
    action.sa_handler = handle_stop_signal;
    sigemptyset(&action.sa_mask);               
    action.sa_flags = 0;
    

    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("sigaction SIGINT");
        return -1;
    }

    if (sigaction(SIGTERM, &action, NULL) == -1) {
        perror("sigaction SIGTERM");
        return -1;
    }

    return 0;
}


/*
    Prints shared memory content.
*/
void print_mem(shm_stc* pst) {
    int line = 0;
    uint64_t mask = 1;
    
    while (line < 8) {
        for (int i = 0; i<8; i++) {
            if (mask & pst->pattern)
                printf("■ ");
            else
                printf("□ ");
            mask <<= 1;
        }    
        printf("\t%s\n", &pst->text[line*SHM_TEXT_LINE_LEN]);
        line++;
    }
    
    while (line < SHM_TEXT_LINE_COUNT) {
        printf("\t%s\n", &pst->text[line*SHM_TEXT_LINE_LEN]);
        line++;
    }
}

int main(int argc, char** argv) {
    // Registering signal handlers
    install_signal_handlers();

    // Allocating shared memory segment
    shmem_fd fd = setup_shared_memory();
    if (fd == -1) return 1;

    // Mapping to virtual memory
    shm_stc* pstc = map_shared_structure(fd);

    // Loading book
    book bk;
    if (load_book(BOOK_FNAME, &bk) == -1) {
        perror("The writer failed to load the book.");
        return 1;
    }
    printf("Book loaded.\n");

    // Sleep time definition
    struct timespec sleep_time = {
        .tv_sec = 3,    // Whole seconds
        .tv_nsec = 0    // Additional nanoseconds
    };

    // Main loop
    running = 1;
    while (running) {
        // Clearing terminal screen
        printf("\033[2J\033[H");
        fflush(stdout);
        // Filling the structure with rng roll
        getrandom((void*)&(pstc->pattern), sizeof(uint64_t), 0);
        get_random_lines(&bk, pstc->text, 8, SHM_TEXT_LINE_COUNT, SHM_TEXT_LINE_LEN);
        // Printing and sleep
        print_mem(pstc);
        nanosleep(&sleep_time, NULL);
    }
    
    // Releasing book memory
    release_book_memory(&bk);

    // Unmapping shared memory
    unmap_shared_structur(pstc);

    // Disconnecting from shared memory
    close_shared_memory(fd);

    // Releasing shared memory from the system
    release_shared_memory();

    printf("\nWriter is stopped.\n");
}