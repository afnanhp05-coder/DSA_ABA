
#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

void initialize() {
    int i;
    for (i = 0; i < SIZE; i++) {
        hashTable[i] = -1;
    }
}

int hashFunction(int key) {
    return key % SIZE;
}

void insert(int key) {
    int index = hashFunction(key);
    int i;

    for (i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (hashTable[pos] == -1) {
            hashTable[pos] = key;
            printf("Element inserted successfully.\n");
            return;
        }
    }

    printf("Hash table is full!\n");
}

void search(int key) {
    int index = hashFunction(key);
    int i;

    for (i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (hashTable[pos] == -1) {
            break;
        }

        if (hashTable[pos] == key) {
            printf("Element found at index %d\n", pos);
            return;
        }
    }

    printf("Element not found!\n");
}

void deleteElement(int key) {
    int index = hashFunction(key);
    int i;

    for (i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (hashTable[pos] == -1) {
            break;
        }

        if (hashTable[pos] == key) {
            hashTable[pos] = -2;
            printf("Element deleted successfully.\n");
            return;
        }
    }

    printf("Element not found!\n");
}

void display() {
    int i;

    printf("\nHash Table:\n");

    for (i = 0; i < SIZE; i++) {
        printf("Index %d : ", i);

        if (hashTable[i] == -1)
            printf("Empty");
        else if (hashTable[i] == -2)
            printf("Deleted");
        else
            printf("%d", hashTable[i]);

        printf("\n");
    }
}

int main() {
    int choice, key;

    initialize();

    while (1) {
        printf("\n--- HASHING OPERATIONS ---");
        printf("\n1. Insert");
        printf("\n2. Search");
        printf("\n3. Delete");
        printf("\n4. Display");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter element: ");
                scanf("%d", &key);
                insert(key);
                break;

            case 2:
                printf("Enter element to search: ");
                scanf("%d", &key);
                search(key);
                break;

            case 3:
                printf("Enter element to delete: ");
                scanf("%d", &key);
                deleteElement(key);
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
