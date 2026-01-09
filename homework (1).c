 #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

int main() {
    printf("Starting homework... PID: %d\n", getpid());
    printf("Press Ctrl+C to stop\n\n");
    
    // Allouer 50 MB de RAM
    size_t ram_size = 50 * 1024 * 1024; // 50 MB
    char* ram_buffer = (char*)malloc(ram_size);
    
    if (ram_buffer == NULL) {
        printf("Error: Cannot allocate memory\n");
        return 1;
    }
    
    printf("Allocated %zu MB of RAM\n", ram_size / (1024 * 1024));
    
    // Remplir la mémoire pour être sûr qu'elle est utilisée
    memset(ram_buffer, 0xAA, ram_size);
    
    int counter = 0;
    double result = 0.0;
    
    // Boucle infinie
    while (1) {
        // Consommer du CPU avec des calculs
        for (int i = 0; i < 1000000; i++) {
            result += (double)i * 3.14159;
            result = result / 2.0;
        }
        
        counter++;
        
        // Afficher un message toutes les 10 itérations
        if (counter % 10 == 0) {
            printf("Still running... iteration %d, result: %f\n", counter, result);
        }
        
        // Petite pause pour ne pas consommer 100% du CPU
        usleep(100000); // 100ms (Sleep(100) → usleep(100000))
    }
    
    // Ce code ne sera jamais atteint
    free(ram_buffer);
    return 0;
}