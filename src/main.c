#include <string.h>
#include <unistd.h>

int main(/* int argc, char* argv[] */) {
    const char* sample_string = "Hello Fold!\n";
    write(1, sample_string, strlen(sample_string));
    return 0;
}
