#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct {
    int id;
    int popularity;
    int accessTime;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int capacity;
    int count;
    int currentTime;
} Shelf;

void initializeShelf(Shelf *shelf, int capacity) {
    shelf->capacity = capacity;
    shelf->count = 0;
    shelf->currentTime = 0;
    
    for (int i = 0; i < MAX_BOOKS; i++) {
        shelf->books[i].id = -1;
        shelf->books[i].popularity = 0;
        shelf->books[i].accessTime = -1;
    }
}

int findBookById(Shelf *shelf, int id) {
    for (int i = 0; i < shelf->count; i++) {
        if (shelf->books[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findLeastRecentlyUsed(Shelf *shelf) {
    if (shelf->count == 0) return -1;
    
    int lruIndex = 0;
    int minTime = shelf->books[0].accessTime;
    
    for (int i = 1; i < shelf->count; i++) {
        if (shelf->books[i].accessTime < minTime) {
            minTime = shelf->books[i].accessTime;
            lruIndex = i;
        }
    }
    
    return lruIndex;
}

void addBook(Shelf *shelf, int id, int popularity) {
    shelf->currentTime++;
    
    int existingIndex = findBookById(shelf, id);
    if (existingIndex != -1) {
        shelf->books[existingIndex].popularity = popularity;
        shelf->books[existingIndex].accessTime = shelf->currentTime;
        printf("Book %d updated with popularity %d\n", id, popularity);
        return;
    }
    
    if (shelf->count >= shelf->capacity) {
        int lruIndex = findLeastRecentlyUsed(shelf);
        if (lruIndex != -1) {
            printf("Removing least recently used book %d to make space\n", 
                   shelf->books[lruIndex].id);
            
            for (int i = lruIndex; i < shelf->count - 1; i++) {
                shelf->books[i] = shelf->books[i + 1];
            }
            shelf->count--;
        }
    }
    
    if (shelf->count < shelf->capacity) {
        shelf->books[shelf->count].id = id;
        shelf->books[shelf->count].popularity = popularity;
        shelf->books[shelf->count].accessTime = shelf->currentTime;
        shelf->count++;
        printf("Book %d added with popularity %d\n", id, popularity);
    }
}

int accessBook(Shelf *shelf, int id) {
    shelf->currentTime++;
    
    int bookIndex = findBookById(shelf, id);
    if (bookIndex != -1) {
        shelf->books[bookIndex].accessTime = shelf->currentTime;
        return shelf->books[bookIndex].popularity;
    }
    
    return -1;
}

void printShelfStatus(Shelf *shelf) {
    printf("\n=== SHELF STATUS (Capacity: %d, Count: %d) ===\n", 
           shelf->capacity, shelf->count);
    for (int i = 0; i < shelf->count; i++) {
        printf("Book ID: %d, Popularity: %d, Last Access: %d\n", 
               shelf->books[i].id, shelf->books[i].popularity, 
               shelf->books[i].accessTime);
    }
}

int main() {
    Shelf shelf;
    int capacity, Q;
    
    printf("Enter shelf capacity and number of operations: ");
    scanf("%d %d", &capacity, &Q);
    
    initializeShelf(&shelf, capacity);
    
    for (int i = 0; i < Q; i++) {
        char operation[10];
        int x, y;
        
        printf("Enter operation (ADD/ACCESS): ");
        scanf("%s", operation);
        
        if (strcmp(operation, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            addBook(&shelf, x, y);
        } else if (strcmp(operation, "ACCESS") == 0) {
            scanf("%d", &x);
            int result = accessBook(&shelf, x);
            printf("ACCESS %d: %d\n", x, result);
        }
    }
    
    printShelfStatus(&shelf);
    
    return 0;
}
