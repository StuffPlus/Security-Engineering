#include <stdio.h>
#include <stdlib.h>

#define BUFSIZE 32768

void handle_tcp_request() {
    char data[BUFSIZE];
    unsigned int *ret_addr_ptr = (unsigned int*)(&data[BUFSIZE] + 4); // Guessing EBP is at +0, RET at +4
    
    printf("Buffer start: %p\n", data);
    printf("Buffer end:   %p\n", &data[BUFSIZE]);
    printf("Guess Ret:    %p\n", ret_addr_ptr);
    
    // Actual return address is usually at EBP + 4
    // We can find EBP using inline asm or builtin
    void *frame_addr = __builtin_frame_address(0);
    printf("Frame (EBP):  %p\n", frame_addr);
    printf("Real Ret:     %p\n", (char*)frame_addr + 4);
    
    long diff = (char*)frame_addr + 4 - (char*)data;
    printf("Offset to RET: %ld\n", diff);
}

int main() {
    handle_tcp_request();
    return 0;
}
