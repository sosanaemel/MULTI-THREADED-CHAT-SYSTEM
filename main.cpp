#include "socket_helper.h"

int main() {
    int choice;
    
    printf("=== Socket Chat Application ===\n");
    printf("1. Run Server\n");
    printf("2. Run Client\n");
    printf("Enter your choice: ");
    
    scanf("%d", &choice);
    
    if(choice == 1) {
        runServer();
    } else if(choice == 2) {
        runClient();
    } else {
        printf("Invalid choice!\n");
    }
    
    return 0;
}
