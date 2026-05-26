#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[], char *envp[]) {
    // Find SHELLCODE in environment
    for (int i = 0; envp[i] != NULL; i++) {
        if (strncmp(envp[i], "SHELLCODE=", 10) == 0) {
            printf("Found SHELLCODE at: %p\n", envp[i]);
            printf("Shellcode content starts at: %p\n", envp[i] + 10);
            printf("Address value: 0x%08lx\n", (unsigned long)(envp[i] + 10));
            
            // Print first few bytes
            printf("First bytes: ");
            for (int j = 0; j < 20; j++) {
                printf("%02x ", (unsigned char)(envp[i] + 10)[j]);
            }
            printf("\n");
            break;
        }
    }
    
    // Also execute the vulnerable program with same environment
    printf("\nNow executing /var/coursework/level9/9 with this environment...\n");
    execve("/var/coursework/level9/9", argv, envp);
    
    return 0;
}
