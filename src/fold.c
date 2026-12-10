#include <string.h>
#include <unistd.h>

void print_string_experiment() {
    const char* sample_string = "Hello Fold!\n";
    write(1, sample_string, strlen(sample_string));
}
