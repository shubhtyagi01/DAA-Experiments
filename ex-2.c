
#include <stdio.h>
#include <time.h>

// MERGE FUNCTION
void merge(int arr[], int low, int mid, int high) {

    int temp[1000];
    int i = low;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= high) {

        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];

        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= high)
        temp[k++] = arr[j++];

    for (i = low, k = 0; i <= high; i++, k++)
        arr[i] = temp[k];
}

// MERGE SORT
void mergeSort(int arr[], int low, int high) {

    if (low < high) {

        int mid = (low + high) / 2;

        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}

// PARTITION FUNCTION
int partition(int arr[], int low, int high) {

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (arr[j] <= pivot) {

            i++;

            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

// QUICK SORT
void quickSort(int arr[], int low, int high) {

    if (low < high) {

        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// DISPLAY ARRAY
void display(int arr[], int n) {

    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

// MAIN FUNCTION
int main() {

    int n;
    int arr[1000], mergeArr[1000], quickArr[1000];

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 1 || n > 1000) {
        printf("Invalid number of elements!\n");
        return 1;
    }

    printf("Enter elements:\n");

    for (int i = 0; i < n; i++) {

        scanf("%d", &arr[i]);

        mergeArr[i] = arr[i];
        quickArr[i] = arr[i];
    }

    // MERGE SORT TIME
    clock_t start = clock();

    mergeSort(mergeArr, 0, n - 1);

    clock_t end = clock();

    double mergeTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    // QUICK SORT TIME
    start = clock();

    quickSort(quickArr, 0, n - 1);

    end = clock();

    double quickTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    // DISPLAY RESULTS
    printf("\nMerge Sort Result:\n");
    display(mergeArr, n);

    printf("\nQuick Sort Result:\n");
    display(quickArr, n);

    // PERFORMANCE COMPARISON
    printf("\n--- PERFORMANCE COMPARISON ---\n");

    printf("Merge Sort Time: %f seconds\n", mergeTime);

    printf("Quick Sort Time: %f seconds\n", quickTime);

    return 0;
}
