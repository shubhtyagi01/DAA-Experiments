
#include <stdio.h>
#include <stdlib.h>

struct Activity {
    int start;
    int finish;
    int id;
};

// Compare activities by finish time
int compare(const void *a, const void *b) {

    struct Activity *x = (struct Activity *)a;
    struct Activity *y = (struct Activity *)b;

    return (x->finish > y->finish) -
           (x->finish < y->finish);
}

// Activity Selection Function
void activitySelection(struct Activity arr[], int n) {

    // Sort activities by finish time
    qsort(arr, n, sizeof(struct Activity), compare);

    int lastFinish = -1;
    int count = 0;

    printf("\nSelected Activities:\n");

    for (int i = 0; i < n; i++) {

        // Select if activity does not overlap
        if (arr[i].start >= lastFinish) {

            printf("Activity %d: Start = %d, Finish = %d\n",
                   arr[i].id,
                   arr[i].start,
                   arr[i].finish);

            lastFinish = arr[i].finish;
            count++;
        }
    }

    printf("\nMaximum Number of Activities: %d\n", count);
}

// Main Function
int main() {

    int n;

    struct Activity arr[100];

    printf("Enter number of activities: ");
    scanf("%d", &n);

    if (n < 1 || n > 100) {
        printf("Invalid number of activities!\n");
        return 1;
    }

    printf("\nEnter start and finish time of activities:\n");

    for (int i = 0; i < n; i++) {

        arr[i].id = i + 1;

        printf("Activity %d: ", i + 1);

        scanf("%d %d",
              &arr[i].start,
              &arr[i].finish);

        if (arr[i].start < 0 ||
            arr[i].finish <= arr[i].start) {

            printf("Invalid activity time!\n");
            return 1;
        }
    }

    activitySelection(arr, n);

    return 0;
}
