#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

int findOptimalPage(int frames[], int pages[], int n, int capacity, int currentIndex);
void optimalPageReplacement(int pages[], int n, int capacity);

int main() {
    int n, capacity;
    
    printf("===== Optimal Page Replacement Algorithm =====\n\n");
    
    printf("Enter number of frames: ");
    scanf("%d", &capacity);
    
    printf("Enter number of pages in reference string: ");
    scanf("%d", &n);
    
    int pages[n];
    
    printf("\nEnter the reference string:\n");
    for(int i = 0; i < n; i++) {
        printf("Page %d: ", i + 1);
        scanf("%d", &pages[i]);
    }
    
    optimalPageReplacement(pages, n, capacity);
    
    return 0;
}

int findOptimalPage(int frames[], int pages[], int n, int capacity, int currentIndex) {
    int farthest = currentIndex;
    int replaceIndex = -1;
    
    for(int i = 0; i < capacity; i++) {
        int j;
        for(j = currentIndex + 1; j < n; j++) {
            if(frames[i] == pages[j]) {
                if(j > farthest) {
                    farthest = j;
                    replaceIndex = i;
                }
                break;
            }
        }
        
        // If page not found in future, replace it
        if(j == n) {
            return i;
        }
    }
    
    return (replaceIndex == -1) ? 0 : replaceIndex;
}

void optimalPageReplacement(int pages[], int n, int capacity) {
    int frames[capacity];
    int pageFaults = 0, pageHits = 0;
    int frameCount = 0;
    
    // Initialize frames with -1
    for(int i = 0; i < capacity; i++) {
        frames[i] = -1;
    }
    
    printf("\n\n===== Optimal Page Replacement Process =====\n\n");
    printf("Page\tFrames\t\t\tStatus\t\tReplaced\n");
    printf("----\t------\t\t\t------\t\t--------\n");
    
    for(int i = 0; i < n; i++) {
        int currentPage = pages[i];
        bool pageFound = false;
        int replacedPage = -1;
        
        // Check if page already exists in frames
        for(int j = 0; j < capacity; j++) {
            if(frames[j] == currentPage) {
                pageFound = true;
                pageHits++;
                break;
            }
        }
        
        if(!pageFound) {
            // Page fault occurred
            pageFaults++;
            
            if(frameCount < capacity) {
                // There's an empty frame
                frames[frameCount++] = currentPage;
            } else {
                // Find optimal page to replace
                int replaceIndex = findOptimalPage(frames, pages, n, capacity, i);
                replacedPage = frames[replaceIndex];
                frames[replaceIndex] = currentPage;
            }
        }
        
        // Display current state
        printf("%d\t", currentPage);
        for(int j = 0; j < capacity; j++) {
            if(frames[j] == -1) {
                printf("- ");
            } else {
                printf("%d ", frames[j]);
            }
        }
        printf("\t\t%s", pageFound ? "Hit" : "Fault");
        printf("\t\t%s\n", replacedPage == -1 ? "-" : (replacedPage >= 0 ? (char[]){replacedPage + '0', '\0'} : "-"));
    }
    
    // Display Statistics
    printf("\n\n===== Statistics =====\n");
    printf("Total Page References: %d\n", n);
    printf("Total Page Faults: %d\n", pageFaults);
    printf("Total Page Hits: %d\n", pageHits);
    printf("Page Fault Rate: %.2f%%\n", (pageFaults * 100.0) / n);
    printf("Page Hit Rate: %.2f%%\n", (pageHits * 100.0) / n);
    
    printf("\n===== Visual Representation =====\n");
    printf("Reference String:\n");
    for(int i = 0; i < n; i++) {
        printf("%d ", pages[i]);
    }
    printf("\n\n");
}
