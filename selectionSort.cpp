#include <iostream>
using namespace std;

void selectionSort(int arr[], int n) {
    int minIndex, temp;

    for (int i = 0; i < n - 1; i++) { // O(n)
        minIndex = i;

        for (int j = i + 1; j < n; j++) {  // (n-1)+(n-2)....1
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        // karena ada 2 looping, maka:
        // n(n-1)/2 = n^2-n/2
        // ambil derajat yang paling besar yakni n^2
        // Maka jawabannya adalah O(n^2)

        temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

int main() {
    int arr[] = {5, 3, 8, 1, 2};
    int n = 5;

    selectionSort(arr, n);

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}