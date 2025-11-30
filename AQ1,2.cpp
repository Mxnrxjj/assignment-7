#include <iostream>
using namespace std;

void display(int arr[], int n) {
    for(int i = 0; i < n; i++)
        cout<<arr[i]<<" ";
    cout<<"\n";
}

//==================== SELECTION SORT ==================== 
void selectionSort(int arr[], int n) {
    int i, j, minIndex, temp;
    for(i = 0; i < n - 1; i++) {
        minIndex = i;
        for(j = i + 1; j < n; j++)
            if(arr[j] < arr[minIndex])
                minIndex = j;

        temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

//==================== INSERTION SORT ====================
void insertionSort(int arr[], int n) {
    int i, key, j;
    for(i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

//==================== BUBBLE SORT ===================
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for(i = 0; i < n - 1; i++)
        for(j = 0; j < n - 1 - i; j++)
            if(arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

//==================== MERGE SORT ====================
void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int *L = new int[n1];
    int *R = new int[n2];

    for(i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for(j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0;
    j = 0;
    k = l;

    while(i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];

    while(i < n1) arr[k++] = L[i++];
    while(j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int l, int r) {
    if(l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

//==================== QUICK SORT ====================
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for(int j = low; j < high; j++)
        if(arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

//==================== IMPROVED SELECTION SORT ====================
void improvedSelectionSort(int arr[], int n) {
    int left = 0, right = n - 1;
    int i, minIndex, maxIndex, temp;

    while(left < right) {
        minIndex = left;
        maxIndex = right;

        for(i = left; i <= right; i++) {
            if(arr[i] < arr[minIndex]) minIndex = i;
            if(arr[i] > arr[maxIndex]) maxIndex = i;
        }

        temp = arr[left];
        arr[left] = arr[minIndex];
        arr[minIndex] = temp;

        if(maxIndex == left) maxIndex = minIndex;

        temp = arr[right];
        arr[right] = arr[maxIndex];
        arr[maxIndex] = temp;

        left++;
        right--;
    }
}

int main() {
    int arr[100], n, choice;
    
    cout<<"Enter number of elements: ";
    cin>>n;

    cout<<"Enter " << n << " elements: ";
    for(int i = 0; i < n; i++)
        cin>>arr[i];

    cout<<"\nMenu:\n";
    cout<<"1. Selection Sort\n";
    cout<<"2. Insertion Sort\n";
    cout<<"3. Bubble Sort\n";
    cout<<"4. Merge Sort\n";
    cout<<"5. Quick Sort\n";
    cout<<"6. Improved Selection Sort\n";
    cout<<"Enter choice: ";
    cin>>choice;

    switch(choice) {
        case 1: 
            selectionSort(arr, n); 
            break;
        case 2: 
            insertionSort(arr, n); 
            break;
        case 3: 
            bubbleSort(arr, n); 
            break;
        case 4: 
            mergeSort(arr, 0, n - 1); 
            break;
        case 5: 
            quickSort(arr, 0, n - 1); 
            break;
        case 6: 
            improvedSelectionSort(arr, n); 
            break;
        default: 
            cout<<"Invalid choice!\n"; 
            return 0;
    }

    cout<<"Sorted Array: ";
    display(arr, n);

    return 0;
}

