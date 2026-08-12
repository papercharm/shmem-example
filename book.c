#include "book.h"

#include <malloc.h>
#include <stdio.h>
#include <sys/random.h> // Linux randomizer

/*
    Reads a book file and loads it into the structure.
    -1 if failed.
*/
int load_book(const char* file_name, book* pb) {
    
    // Opening file
    FILE* file = fopen(file_name, "rb");
    if (file == NULL) {
        perror("fopen");
        return -1;
    }

    // Getting file size
    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(file);
        return -1;
    }

    long file_size = ftell(file);
    if (file_size < 0) {
        perror("ftell");
        fclose(file);
        return -1;
    }

    rewind(file);

    // Allocating memory buffer
    pb->data = malloc((size_t)file_size + 1);
    if (pb->data == NULL) {
        perror("malloc");
        fclose(file);
        return -1;
    }

    // Reading file into the buffer
    size_t bytes_read = fread(
        pb->data, 
        1, 
        (size_t)file_size, 
        file);

    if (bytes_read != (size_t)file_size) {
        if (ferror(file))
            perror("fread");
        free(pb->data);
        fclose(file);
        return -1;
    }

    // Closing file
    fclose(file);

    // Replacing new lines with termination
    // and counting lines
    pb->data[bytes_read] = '\0';

    pb->line_count = 1;

    // We need to count lines first to allocate buffer
    for (size_t i = 0; i < bytes_read; i++) {
        if (pb->data[i] == '\n')
            pb->line_count++;
    }

    pb->lines = malloc(pb->line_count * sizeof(char**));
    if (pb->lines == NULL) {
        perror("malloc");
        free(pb->data);
        return -1;
    }

    size_t line_index = 0;
    pb->lines[line_index] = pb->data;
    line_index++;

    for (size_t i = 0; i < bytes_read; ++i) {
        if (pb->data[i] == '\n') {
            pb->data[i] = '\0';
            pb->lines[line_index] = &pb->data[i + 1];
            line_index++;
        }
    }

    return 0;
}



/*
    Releases memory occupied by a book.
*/
int release_book_memory(book* pb) {
    free(pb->data);
    free(pb->lines);
    pb->line_count = -1;
}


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
int get_random_lines(book* pb, char* buffer, size_t line_count, size_t buf_line_count, size_t buf_line_len) {
    if (line_count > buf_line_count)
        line_count = buf_line_count;
    
    // Picking a random line in the file
    size_t src_line = 0;
    getrandom(&src_line, sizeof(size_t), 0);
    if (src_line >= pb->line_count)
        src_line = src_line % (pb->line_count);

    // Rewinding to the start of a paragraph of text
    while (src_line > 0 && pb->lines[src_line-1][0] != '\0')
        src_line--;

    // Copying lines
    size_t trg_line = 0;
    while (trg_line < line_count && src_line < pb->line_count) {
        int i = 0;
        while (i < buf_line_len && pb->lines[src_line][i] != '\0') {
            buffer[trg_line * buf_line_len + i] = pb->lines[src_line][i];
            i++;
        }
        // Inserting the terminator
        if (i == buf_line_len)
            buffer[trg_line * buf_line_len + i - 1] = '\0';
        else 
            buffer[trg_line * buf_line_len + i] = '\0';

        trg_line++;
        src_line++;
    }

    // If there were not enough lines
    if (trg_line < line_count) {
        while (trg_line < line_count) {
            buffer[trg_line*buf_line_len] = '\0';
            trg_line++;
        }
    }

    return 0;
}