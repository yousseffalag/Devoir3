#include "priorityqueue.h"
#include <stdio.h>
#include <stdlib.h>

/*
   Crée un Node (Event) dynamique.
   Chaque Node est alloué dynamiquement pour que le heap
   possède sa propre copie, ce qui évite les problèmes si
   l'objet original est modifié ou supprimé ailleurs.
*/
Node* createNode(const Node* data) {
    Node* node = (Node*)malloc(sizeof(Node));
    *node = *data; // Copie complète de tous les champs
    return node;
}

/*
   Échange deux pointeurs vers Node.
   Utile pour réorganiser les éléments dans le heap sans
   copier tout le contenu des Nodes.
*/
static void swap(Node** a, Node** b) {
    Node* tmp = *a;
    *a = *b;
    *b = tmp;
}

/*
   Rééquilibrage vers le haut (Heapify Up)
   - Sert lors de l'insertion d'un nouvel élément.
   - On remonte le Node tant que sa priorité est supérieure
     à celle de son parent.
*/
static void heapifyUp(PriorityQueue* queue, int index) {
    int parent = (index - 1) / 2;
    Node* bottom = queue->heapArray[index]; // Sauvegarde du Node à insérer

    while (index > 0 && queue->comparator(queue->heapArray[parent], bottom) < 0) {
        // On déplace le parent vers le bas pour faire de la place
        queue->heapArray[index] = queue->heapArray[parent];
        index = parent;
        parent = (parent - 1) / 2;
    }
    // Place le Node à sa position correcte
    queue->heapArray[index] = bottom;
}

/*
   Rééquilibrage vers le bas (Heapify Down)
   - Sert lors de la suppression du max (racine)
   - On descend le Node jusqu'à trouver sa position correcte
*/
static void heapifyDown(PriorityQueue* queue, int index) {
    int largerChild;
    Node* top = queue->heapArray[index];

    while (index < queue->size / 2) { // Tant que le Node a au moins un enfant
        int left = 2 * index + 1;
        int right = left + 1;

        // Choisir l'enfant avec la plus grande priorité
        if (right < queue->size && queue->comparator(queue->heapArray[left], queue->heapArray[right]) < 0)
            largerChild = right;
        else
            largerChild = left;

        // Si le Node est déjà plus grand que son plus grand enfant, stop
        if (queue->comparator(top, queue->heapArray[largerChild]) >= 0)
            break;

        // Descend l'enfant vers le haut
        queue->heapArray[index] = queue->heapArray[largerChild];
        index = largerChild;
    }
    queue->heapArray[index] = top; // Place le Node final
}

/*
   Crée un PriorityQueue vide
   - On alloue le tableau de pointeurs Node* de taille 'capacity'
   - Le comparator sert à comparer deux Nodes (gain par ex.)
   - Le printer permet d'afficher facilement un Node
*/
PriorityQueue* createQueue(int capacity, Comparator comp, Printer printer) {
    PriorityQueue* queue = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    queue->capacity = capacity;
    queue->size = 0;
    queue->heapArray = (Node**)malloc(sizeof(Node*) * capacity);
    queue->comparator = comp;
    queue->printer = printer;
    return queue;
}

/*
   Insère un Node dans le heap
   - Crée une copie dynamique du Node
   - Fait remonter le Node si nécessaire
   - Retourne 0 si le heap est plein
*/
int insert(PriorityQueue* queue, Node data) {
    if (queue->size == queue->capacity) return 0; // Heap plein

    queue->heapArray[queue->size] = createNode(&data);
    heapifyUp(queue, queue->size++); // Rééquilibrage vers le haut
    return 1;
}

/*
   Supprime et retourne le max (racine du heap)
   - Place le dernier Node à la racine
   - Rééquilibre vers le bas
   - Libère la mémoire du Node supprimé
*/
Node deleteMax(PriorityQueue* queue) {
    Node* root = queue->heapArray[0];
    queue->heapArray[0] = queue->heapArray[--queue->size];
    heapifyDown(queue, 0);

    Node data = *root;
    free(root);
    return data;
}

/*
   Retourne le max sans le supprimer
*/
Node peek(const PriorityQueue* queue) {
    return *queue->heapArray[0];
}

/*
   Vérifie si le heap est vide
*/
int isEmpty(const PriorityQueue* queue) {
    return queue->size == 0;
}

/*
   Change la priorité (gain) d'un Node
   - On remplace le Node complet par le nouveau
   - Puis on rééquilibre le heap selon l'évolution de la priorité
*/
void changePriority(PriorityQueue* queue, int index, const Node* newData) {
    Node old = *queue->heapArray[index];
    *queue->heapArray[index] = *newData;

    if (queue->comparator(&old, queue->heapArray[index]) < 0)
        heapifyUp(queue, index);
    else
        heapifyDown(queue, index);
}

/*
   Affiche le heap complet
   - Utilise le printer pour chaque Node
*/
void displayHeap(const PriorityQueue* queue) {
    for (int i = 0; i < queue->size; i++) {
        queue->printer(queue->heapArray[i]);
        printf(" | ");
    }
    printf("\n");
}

/*
   Comparator pour Node basé sur 'gain' (Max Heap)
   - Retourne positif si b est plus grand que a
   - Permet d'utiliser la même fonction pour heapify
*/
int dataTypeComparator(const Node* a, const Node* b) {
    if (a->gain < b->gain) return -1;
    if (a->gain > b->gain) return 1;
    return 0;
}

/*
   Affiche un Node
*/
void eventPrinter(const Node* e) {
    printf("(%d, %s, %.2f)", e->idEvent, e->title, e->gain);
}
