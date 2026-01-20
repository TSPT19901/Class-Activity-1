#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main() {
    int source_fd, dest_fd, bytes_read, bytes_written;
    char buffer[BUFFER_SIZE];

    // Open the source file (result.txt)
    source_fd = open("result.txt", O_RDONLY);
    if (source_fd == -1) {
        perror("Error opening source file");
        return 1;
    }

    // Open or create the destination file (copyresult.txt)
    dest_fd = open("copyresult.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd == -1) {
        perror("Error opening/creating destination file");
        close(source_fd);
        return 1;
    }

    // Read from source file and write to destination file
    while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written == -1) {
            perror("Error writing to destination file");
            close(source_fd);
            close(dest_fd);
            return 1;
        }
    }

    if (bytes_read == -1) {
        perror("Error reading source file");
    }

    // Close both files
    close(source_fd);
    close(dest_fd);

    printf("File copied successfully!\n");
    return 0;
}

