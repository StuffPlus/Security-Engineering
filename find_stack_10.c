#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Helper to estimate stack location for Challenge 10
void print_stack() {
    char buffer[32768];
    printf("Estimated 'data' buffer address: %p\n", buffer);
}

int main() {
    printf("Stack Address Finder\n");
    printf("--------------------\n");
    print_stack();
    printf("\nRun this multiple times. The address will change slightly due to environment,\n");
    printf("but Challenge 10 shifts it by up to 16384 (0x4000) bytes.\n");
    printf("We want to pick a target address that is 'safe' for all shifts.\n");
    return 0;
}
