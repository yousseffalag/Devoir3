#include "priorityqueue.h"
#include <cstdlib>
#include <ctime>

/* ================= HEAPIFY UP =================
   - Sert à remonter un Node dans le heap quand sa priorité augmente
   - On compare le Node avec son parent et on remonte tant que nécessaire
*/
void heapifyUp(PriorityQueue& queue, int index) {
    int parent = (index - 1) / 2;
    Node* bottom = queue.heapArray[index]; // Sauvegarde du Node à insérer

    while (index > 0 &&
           queue.comparator(*queue.heapArray[parent], *bottom) < 0) {
        // Déplacer le parent vers le bas
        queue.heapArray[index] = queue.heapArray[parent];
        index = parent;
        parent = (parent - 1) / 2;
    }
    // Place le Node à sa position finale
    queue.heapArray[index] = bottom;
}

/* ================= HEAPIFY DOWN =================
   - Sert à descendre un Node dans le heap quand sa priorité diminue
   - Utile lors de la suppression du max ou du changement de priorité
*/
void heapifyDown(PriorityQueue& queue, int index) {
    int largerChild;
    Node* top = queue.heapArray[index]; // Node à descendre

    while (index < queue.size / 2) { // Tant que Node a au moins un enfant
        int left = 2 * index + 1;
        int right = left + 1;

        // Choisir l'enfant avec la plus grande priorité
        if (right < queue.size &&
            queue.comparator(*queue.heapArray[left],
                             *queue.heapArray[right]) < 0)
            largerChild = right;
        else
            largerChild = left;

        // Si le Node est plus grand que son plus grand enfant, stop
        if (queue.comparator(*top,
                             *queue.heapArray[largerChild]) >= 0)
            break;

        // Descend l'enfant vers le haut
        queue.heapArray[index] = queue.heapArray[largerChild];
        index = largerChild;
    }
    queue.heapArray[index] = top; // Place le Node final
}

/* ================= CREATE NODE =================
   - Crée un Node dynamique
   - Chaque Node est alloué séparément pour éviter les problèmes de copie
*/
Node* createNode(const DataType& data) {
    Node* node = new Node;
    *node = data; // Copie complète du DataType
    return node;
}

/* ================= CREATE QUEUE (vide) =================
   - Initialise un heap vide avec capacité et comparator
   - Ne met rien dans le tableau, taille initiale = 0
*/
PriorityQueue* createQueue(int capacity, Comparator comparator) {
    PriorityQueue* queue = new PriorityQueue;
    queue->capacity = capacity;
    queue->size = 0;
    queue->heapArray = new Node*[capacity];
    queue->comparator = comparator;
    return queue;
}

/* ================= CREATE QUEUE (à partir d'un tableau) =================
   - On insère tous les éléments du tableau
   - Puis on fait heapifyDown depuis le dernier parent
   - Cela crée un heap valide efficacement (O(n) temps)
*/
PriorityQueue* createQueue(DataType* array, int size, Comparator comparator) {
    PriorityQueue* queue = createQueue(size * 2, comparator); // + marge

    for (int i = 0; i < size; i++) {
        queue->heapArray[i] = createNode(array[i]);
        queue->size++;
    }

    // Rééquilibrage complet
    for (int i = (queue->size - 1) / 2; i >= 0; i--)
        heapifyDown(*queue, i);

    return queue;
}

/* ================= INSERT =================
   - Insère un DataType dans le heap
   - Utilise heapifyUp pour rééquilibrer
*/
bool insert(PriorityQueue& queue, DataType data) {
    if (queue.size == queue.capacity)
        return false; // Heap plein

    queue.heapArray[queue.size] = createNode(data);
    heapifyUp(queue, queue.size++);
    return true;
}

/* ================= DELETE MAX =================
   - Supprime et retourne le Node avec la plus haute priorité
   - Remplace la racine par le dernier Node puis heapifyDown
*/
DataType deleteMax(PriorityQueue& queue) {
    Node* root = queue.heapArray[0];
    queue.heapArray[0] = queue.heapArray[--queue.size];
    heapifyDown(queue, 0);

    DataType data = *root;
    delete root; // Libération mémoire
    return data;
}

/* ================= PEEK =================
   - Retourne le max sans le supprimer
*/
DataType peek(const PriorityQueue& queue) {
    return *queue.heapArray[0];
}

/* ================= CHANGE PRIORITY =================
   - Remplace complètement le Node existant par un nouveau DataType
   - Rééquilibre ensuite le heap selon la nouvelle priorité
   - Version générique, ne touche pas aux champs individuellement
*/
void changePriority(PriorityQueue& queue, int index, const DataType& newData) {
    DataType old = *queue.heapArray[index];
    *queue.heapArray[index] = newData; // Remplacement complet

    if (queue.comparator(old, *queue.heapArray[index]) < 0)
        heapifyUp(queue, index);
    else
        heapifyDown(queue, index);
}

/* ================= IS EMPTY =================
   - Vérifie si le heap est vide
*/
bool isEmpty(const PriorityQueue& queue) {
    return queue.size == 0;
}

/* ================= COMPARATOR =================
   - Compare deux DataType selon le gain
   - Sert à organiser le max-heap
*/
int dataTypeComparator(const DataType& e1, const DataType& e2) {
    if (e1.gain < e2.gain) return -1;
    if (e1.gain > e2.gain) return 1;
    return 0;
}

/* ================= CREATE QUEUE AVEC PRINTER =================
   - Permet d’associer une fonction d’affichage au heap
*/
PriorityQueue* createQueue(int capacity,
                           Comparator comparator,
                           Printer printer) {
    PriorityQueue* queue = new PriorityQueue;
    queue->capacity = capacity;
    queue->size = 0;
    queue->heapArray = new Node*[capacity];
    queue->comparator = comparator;
    queue->printer = printer;
    return queue;
}

/* ================= DISPLAY HEAP =================
   - Affiche tout le heap via la fonction printer
*/
void displayHeap(const PriorityQueue& queue) {
    std::cout << "\nHeapArray:\n";
    for (int i = 0; i < queue.size; i++) {
        queue.printer(*queue.heapArray[i]);
        std::cout << " | ";
    }
    std::cout << "\n";
}

/* ================= EVENT PRINTER =================
   - Affiche un DataType (Event) sous forme lisible
*/
void eventPrinter(const DataType& e) {
    std::cout << "("
              << e.idEvent << ", "
              << e.title << ", "
              << e.gain << ")";
}
