#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <time.h>

void merge(int* arr, int p, int q, int r);
void merge_sort(int* arr, int p, int r);
void insertion_sort(int* arr, int n);

#define N 300000

int main(){
    int arr1[N];
    int arr2[N];

    srand(42); // Same data prior every test

    for(int i = 0; i < N; i++) {
        arr1[i] = rand();
        arr2[i] = arr1[i];
    }

    clock_t start, end;

    int n = sizeof(arr1)/4;

    start = clock();
    merge_sort(arr1, 0, n);
    end = clock();

    double merge_time = (double)(end-start)/CLOCKS_PER_SEC;

  
    for(int i=0; i<n; i++){
        printf("%d\n", arr1[i]);
    }


    start = clock();
    insertion_sort(arr2, n);
    end = clock();

    double insertion_time = (double)(end-start)/CLOCKS_PER_SEC;

    
    for(int i=0; i<n; i++){
        printf("%d\n", arr2[i]);
    }
    

    printf("Array sorted in %.10lf with merge sort\n", merge_time);

    printf("Array sorted in %.10lf with insertion sort\n", insertion_time);
    return 0;
}

void insertion_sort(int* arr, int n){
    for(int j=1; j<n; j++){
        int i = j-1;
        int key = arr[j];
        while(i>=0 && arr[i] > key){
            arr[i+1] = arr[i];
            i--; 
        }
        /*
            Example: 5,3,1

            Loop invariant
            At the start of the for loop, array arr[0, j-1], has all the original elements, but sorted in ascending order

            1)It is true at the start - yes, arr[0] consists of original element from arr and it is sorted in ascending order - Initialization
                

            2)It is true for every j after every iteration, arr[0, j-1] is sorted - Maintenance
            1st iteration: key = 3, i = 0 (arr[i] = 5)
                                i>=0? yes, 5>3 yes
                                arr[i+1(1)] = 5 --> 5,5,1
                                i--

                                i>=0? no
                                arr[0] = 3 --> 3,5,1

            3)When the loop ends, we get arr that consists of original elements sorted in ascending order - yes
            


        */

        arr[i+1] = key;
    }
}

void merge(int* arr, int p, int q, int r){
    int n1 = q-p;
    int n2 = r-q;

    int* L = malloc((n1 + 1) * sizeof(int));
    int* R = malloc((n2 + 1) * sizeof(int));

    int l_idx = 0;
    for(int i=p; i<q; i++){
        L[l_idx++] = arr[i];
    }

    int r_idx = 0;
    for(int i=q; i<r; i++){
        R[r_idx++] = arr[i];
    }

    L[l_idx] = INT_MAX;
    R[r_idx] = INT_MAX;

    l_idx = 0;
    r_idx = 0;

    for(int i=p; i<r; i++){
        if(L[l_idx] < R[r_idx]){
            arr[i] = L[l_idx++];
        } else {
            arr[i] = R[r_idx++];
        }
    }
}

void merge_sort(int* arr, int p, int r){
    if(p<r-1){
        int q = (p+r)/2;
        merge_sort(arr, p, q);
        merge_sort(arr, q, r);
        merge(arr, p, q, r);
    }
}