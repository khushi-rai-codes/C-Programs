#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define SIZE 1000
#define HASHES 3

unsigned char counters[SIZE];

uint32_t hash1(const char *s) {
    uint32_t h = 2166136261u;

    while (*s) {
        h ^= (unsigned char)*s++;
        h *= 16777619u;
    }

    return h;
}

uint32_t hash2(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352d;
    x ^= x >> 15;
    x *= 0x846ca68b;
    x ^= x >> 16;

    return x | 1;
}

void getIndexes(const char *key, int indexes[]) {
    uint32_t h1 = hash1(key);
    uint32_t h2 = hash2(h1);

    for (int i = 0; i < HASHES; i++)
        indexes[i] = (h1 + i * h2) % SIZE;
}

void insert(const char *key) {
    int indexes[HASHES];
    getIndexes(key, indexes);

    for (int i = 0; i < HASHES; i++) {
        if (counters[indexes[i]] < 15)
            counters[indexes[i]]++;
    }

    printf("Inserted: %s\n", key);
}

int search(const char *key) {
    int indexes[HASHES];
    getIndexes(key, indexes);

    for (int i = 0; i < HASHES; i++) {
        if (counters[indexes[i]] == 0)
            return 0;
    }

    return 1;
}

void deleteKey(const char *key) {
    int indexes[HASHES];
    getIndexes(key, indexes);

    for (int i = 0; i < HASHES; i++) {
        if (counters[indexes[i]] == 0) {
            printf("Cannot safely delete: %s\n", key);
            return;
        }
    }

    for (int i = 0; i < HASHES; i++)
        counters[indexes[i]]--;

    printf("Deleted counters for: %s\n", key);
}

int main(void) {
    int choice;
    char key[100];

    while (1) {
        printf("\n1. Insert\n2. Search\n3. Delete\n4. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 4)
            break;

        if (choice < 1 || choice > 4) {
            printf("Invalid choice.\n");
            continue;
        }

        printf("Enter key: ");
        scanf("%99s", key);

        switch (choice) {
            case 1:
                insert(key);
                break;

            case 2:
                printf("%s\n",
                    search(key) ? "Possibly present" : "Definitely absent");
                break;

            case 3:
                deleteKey(key);
                break;
        }
    }

    return 0;
}
