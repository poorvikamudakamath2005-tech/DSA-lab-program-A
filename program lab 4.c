
#include <stdio.h>
#include <stdlib.h>

struct Sparse {
    int row;
    int col;
    int value;
};

// Function to create sparse matrix
struct Sparse* createSparse(int *rows, int *cols, int *terms) {
    int i, j, k = 1;

    printf("Enter number of rows and columns: ");
    scanf("%d%d", rows, cols);

    int **matrix = (int**)malloc(*rows * sizeof(int*));

    for (i = 0; i < *rows; i++)
        matrix[i] = (int*)calloc(*cols, sizeof(int));

    printf("Enter matrix elements:\n");

    for (i = 0; i < *rows; i++) {
        for (j = 0; j < *cols; j++) {
            scanf("%d", &matrix[i][j]);
            if (matrix[i][j] != 0)
                k++;
        }
    }

    *terms = k - 1;

    struct Sparse *a =
        (struct Sparse*)malloc(k * sizeof(struct Sparse));

    a[0].row = *rows;
    a[0].col = *cols;
    a[0].value = *terms;

    k = 1;

    for (i = 0; i < *rows; i++) {
        for (j = 0; j < *cols; j++) {
            if (matrix[i][j] != 0) {
                a[k].row = i;
                a[k].col = j;
                a[k].value = matrix[i][j];
                k++;
            }
        }
        free(matrix[i]);
    }

    free(matrix);

    return a;
}

// Function to display sparse matrix
void displaySparse(struct Sparse *a) {
    int i;

    printf("\nRow\tColumn\tValue\n");

    for (i = 0; i <= a[0].value; i++) {
        printf("%d\t%d\t%d\n",
               a[i].row, a[i].col, a[i].value);
    }
}

// Function to display normal matrix
void displayMatrix(struct Sparse *a) {
    int i, j, k = 1;

    for (i = 0; i < a[0].row; i++) {
        for (j = 0; j < a[0].col; j++) {
            if (k <= a[0].value &&
                a[k].row == i && a[k].col == j) {
                printf("%d\t", a[k].value);
                k++;
            } else {
                printf("0\t");
            }
        }
        printf("\n");
    }
}

// Function to add two sparse matrices
struct Sparse* addSparse(struct Sparse *a, struct Sparse *b) {
    int i = 1, j = 1, k = 1;

    if (a[0].row != b[0].row ||
        a[0].col != b[0].col) {
        printf("Matrix addition not possible!\n");
        return NULL;
    }

    struct Sparse *sum =
        (struct Sparse*)malloc(
        (a[0].value + b[0].value + 1) * sizeof(struct Sparse));

    sum[0].row = a[0].row;
    sum[0].col = a[0].col;

    while (i <= a[0].value && j <= b[0].value) {

        if (a[i].row == b[j].row &&
            a[i].col == b[j].col) {

            int value = a[i].value + b[j].value;

            if (value != 0) {
                sum[k].row = a[i].row;
                sum[k].col = a[i].col;
                sum[k].value = value;
                k++;
            }

            i++;
            j++;
        }

        else if (a[i].row < b[j].row ||
                (a[i].row == b[j].row &&
                 a[i].col < b[j].col)) {

            sum[k++] = a[i++];
        }

        else {
            sum[k++] = b[j++];
        }
    }

    while (i <= a[0].value)
        sum[k++] = a[i++];

    while (j <= b[0].value)
        sum[k++] = b[j++];

    sum[0].value = k - 1;

    return sum;
}

// Function to find transpose
struct Sparse* transposeSparse(struct Sparse *a) {
    int i, j, k = 1;

    int rows = a[0].row;
    int cols = a[0].col;
    int terms = a[0].value;

    struct Sparse *t =
        (struct Sparse*)malloc(
        (terms + 1) * sizeof(struct Sparse));

    t[0].row = cols;
    t[0].col = rows;
    t[0].value = terms;

    for (i = 0; i < cols; i++) {
        for (j = 1; j <= terms; j++) {
            if (a[j].col == i) {
                t[k].row = a[j].col;
                t[k].col = a[j].row;
                t[k].value = a[j].value;
                k++;
            }
        }
    }

    return t;
}

// Main function
int main() {
    struct Sparse *a, *b, *sum, *t;
    int r1, c1, terms1;
    int r2, c2, terms2;

    printf("\nEnter First Sparse Matrix\n");
    a = createSparse(&r1, &c1, &terms1);

    printf("\nFirst Matrix:\n");
    displayMatrix(a);

    printf("\nTriplet Representation:\n");
    displaySparse(a);

    printf("\nEnter Second Sparse Matrix\n");
    b = createSparse(&r2, &c2, &terms2);

    printf("\nSecond Matrix:\n");
    displayMatrix(b);

    printf("\nTriplet Representation:\n");
    displaySparse(b);

    printf("\nAddition of Matrices:\n");
    sum = addSparse(a, b);

    if (sum != NULL) {
        displayMatrix(sum);

        printf("\nTriplet Representation of Sum:\n");
        displaySparse(sum);
    }

    printf("\nTranspose of First Matrix:\n");
    t = transposeSparse(a);

    displayMatrix(t);

    printf("\nTriplet Representation of Transpose:\n");
    displaySparse(t);

    free(a);
    free(b);
    free(sum);
    free(t);

    return 0;
}

