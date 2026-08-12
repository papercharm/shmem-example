#ifndef SHMEM1_BOOK_H
#define SHMEM1_BOOK_H

#include <stddef.h>

/* Loaded book lines. */
typedef struct {
    char* data;         // Book text. New line is replaced with \0.
    char** lines;       // Pointers to starts of the lines
    int line_count;     // Number of lines
} book;


/*
    Reads a book file and loads it into the structure.
    -1 if failed.
*/
int load_book(const char* file_name, book* bookp);


/*
    Releases memory occupied by a book.
*/
int release_book_memory(book* bookp);



/*
    Writes random consequtive lines from the given book to the given buffer.
    Writes a random paragraph. If a paragraph exceeds buf_line_count then it is truncated.
    If a paragraph has less that line_count then the next paragraph is also included.
    If no lines are left in the source the rest of the buffer is filled with terminators.
    If source line exceed buffer line length it is truncated.
    line_count - min number of lines to get.
    buf_line_count - number of lines in the buffer
    line_len - width of a line in the buffer (total)
*/
int get_random_lines(book* pb, char* buffer, size_t line_count, size_t buf_line_count, size_t buf_line_len);

#endif