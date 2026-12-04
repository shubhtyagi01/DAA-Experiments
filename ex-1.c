
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure of a BST node
struct Node {
    int data;
    struct Node *left, *right;
};

// Create a new node
struct Node* createNode(int value) {

    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// RECURSIVE INSERTION
struct Node* recursiveInsert(struct Node* root, int value) {

    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = recursiveInsert(root->left, value);

    else if (value > root->data)
        root->right = recursiveInsert(root->right, value);

    return root;
}

// ITERATIVE INSERTION
struct Node* iterativeInsert(struct Node* root, int value) {

    struct Node* newNode = createNode(value);

    if (root == NULL)
        return newNode;

    struct Node* current = root;
    struct Node* parent = NULL;

    while (current != NULL) {

        parent = current;

        if (value < current->data)
            current = current->left;

        else if (value > current->data)
            current = current->right;

        else {
            free(newNode);
            return root;
        }
    }

    if (value < parent->data)
        parent->left = newNode;

    else
        parent->right = newNode;

    return root;
}

// RECURSIVE SEARCH
int recursiveSearch(struct Node* root, int key) {

    if (root == NULL)
        return 0;

    if (root->data == key)
        return 1;

    if (key < root->data)
        return recursiveSearch(root->left, key);

    return recursiveSearch(root->right, key);
}

// ITERATIVE SEARCH
int iterativeSearch(struct Node* root, int key) {

    struct Node* current = root;

    while (current != NULL) {

        if (current->data == key)
            return 1;

        if (key < current->data)
            current = current->left;

        else
            current = current->right;
    }

    return 0;
}

// INORDER TRAVERSAL
void inorder(struct Node* root) {

    if (root == NULL)
        return;

    inorder(root->left);

    printf("%d ", root->data);

    inorder(root->right);
}

// FREE MEMORY
void freeTree(struct Node* root) {

    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);

    free(root);
}

// MAIN FUNCTION
int main() {

    struct Node* recursiveRoot = NULL;
    struct Node* iterativeRoot = NULL;

    int n, key;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 1 || n > 1000) {
        printf("Invalid number of elements!\n");
        return 1;
    }

    int arr[1000];

    printf("Enter elements:\n");

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // RECURSIVE INSERTION TIME
    clock_t start = clock();

    for (int i = 0; i < n; i++)
        recursiveRoot =
            recursiveInsert(recursiveRoot, arr[i]);

    clock_t end = clock();

    double recursiveTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    // ITERATIVE INSERTION TIME
    start = clock();

    for (int i = 0; i < n; i++)
        iterativeRoot =
            iterativeInsert(iterativeRoot, arr[i]);

    end = clock();

    double iterativeTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    // DISPLAY BST
    printf("\nRecursive BST Inorder: ");
    inorder(recursiveRoot);

    printf("\nIterative BST Inorder: ");
    inorder(iterativeRoot);

    // SEARCH ELEMENT
    printf("\n\nEnter element to search: ");
    scanf("%d", &key);

    printf("\nRecursive Search: ");

    if (recursiveSearch(recursiveRoot, key))
        printf("Element Found\n");
    else
        printf("Element Not Found\n");

    printf("Iterative Search: ");

    if (iterativeSearch(iterativeRoot, key))
        printf("Element Found\n");
    else
        printf("Element Not Found\n");

    // SEARCH PERFORMANCE COMPARISON
    int repetitions = 100000;
    volatile int count = 0;

    start = clock();

    for (int i = 0; i < repetitions; i++)
        count += recursiveSearch(recursiveRoot, key);

    end = clock();

    double recursiveSearchTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();

    for (int i = 0; i < repetitions; i++)
        count += iterativeSearch(iterativeRoot, key);

    end = clock();

    double iterativeSearchTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    // DISPLAY PERFORMANCE
    printf("\n--- PERFORMANCE COMPARISON ---\n");

    printf("Recursive Insertion: %f seconds\n",
           recursiveTime);

    printf("Iterative Insertion: %f seconds\n",
           iterativeTime);

    printf("Recursive Search: %f seconds\n",
           recursiveSearchTime);

    printf("Iterative Search: %f seconds\n",
           iterativeSearchTime);

    freeTree(recursiveRoot);
    freeTree(iterativeRoot);

    return 0;
}
