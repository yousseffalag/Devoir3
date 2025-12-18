#include <stdio.h>

/* 
   Fonction pour échanger deux entiers
*/
void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/*
   Heapify : rééquilibrage du sous-arbre en max-heap
   i : index du noeud racine du sous-arbre
   n : taille du heap
*/
void heapify(int arr[], int n, int i) {
    int largest = i;        // initialement la racine
    int left = 2 * i + 1;   // fils gauche
    int right = 2 * i + 2;  // fils droit

    // Vérifie si le fils gauche est plus grand
    if (left < n && arr[left] > arr[largest])
        largest = left;

    // Vérifie si le fils droit est plus grand
    if (right < n && arr[right] > arr[largest])
        largest = right;

    // Si la racine n'est pas la plus grande
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest); // récursion sur le sous-arbre affecté
    }
}

/*
   Tri par tas (Heap Sort)
*/
void heapSort(int arr[], int n) {
    // 1. Construire un max-heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // 2. Extraire les éléments un par un
    for (int i = n - 1; i >= 0; i--) {
        // Déplacer la racine (max) à la fin
        swap(&arr[0], &arr[i]);

        // Rééquilibrer le heap réduit
        heapify(arr, i, 0);
    }
}

/*
   Affichage d'un tableau
*/
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/*
   Programme principal
*/
int main() {
    int arr[] = {70, 40, 100, 20, 50, 80, 60, 10, 90, 30};
    int n = sizeof(arr)/sizeof(arr[0]);

    printf("Tableau avant tri:\n");
    printArray(arr, n);

    heapSort(arr, n);

    printf("\nTableau après tri croissant:\n");
    printArray(arr, n);

    return 0;
}
