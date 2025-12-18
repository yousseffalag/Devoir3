#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 
   Définition de notre DataType : Event
   Chaque événement contient :
   - un identifiant unique idEvent
   - un titre (title) pour décrire l'événement
   - un gain (gain) qui servira de priorité dans le heap
   Ce type est simple mais suffisant pour illustrer un max-heap.
*/
typedef struct {
    int idEvent;
    char title[50];
    double gain;
} Event;

/* Alias pour Node
   - On appelle un Event "Node" pour rester cohérent avec les terminologies de heap
   - Cela permet de généraliser le code si on veut changer le DataType plus tard
*/
typedef Event Node;

/* Comparator
   - Fonction qui compare 2 Nodes et retourne :
       < 0 si a < b
       0 si a == b
       > 0 si a > b
   - Permet d’utiliser différents critères pour le heap (ici gain)
*/
typedef int (*Comparator)(const Node*, const Node*);

/* Printer
   - Fonction pour afficher un Node
   - Permet de séparer l’affichage de la logique du heap
*/
typedef void (*Printer)(const Node*);

/* PriorityQueue (Max-Heap)
   - heapArray : tableau dynamique de pointeurs vers les Nodes
   - capacity : capacité maximale du heap
   - size : nombre actuel d’éléments dans le heap
   - comparator : fonction pour comparer deux Nodes
   - printer : fonction pour afficher un Node
   Cette structure est générique et peut contenir n’importe quel Node
*/
typedef struct {
    Node** heapArray;
    int capacity;
    int size;
    Comparator comparator;
    Printer printer;
} PriorityQueue;

/* Fonctions principales pour manipuler le heap */
Node* createNode(const Node* data);                   // Crée un Node dynamique
PriorityQueue* createQueue(int capacity, Comparator comp, Printer printer); // Crée un heap vide
int insert(PriorityQueue* queue, Node data);          // Insère un Node dans le heap
Node deleteMax(PriorityQueue* queue);                 // Supprime et retourne le max
Node peek(const PriorityQueue* queue);                // Retourne le max sans le supprimer
int isEmpty(const PriorityQueue* queue);             // Vérifie si le heap est vide
void changePriority(PriorityQueue* queue, int index, const Node* newData); // Modifie la priorité d’un Node
void displayHeap(const PriorityQueue* queue);        // Affiche tout le heap
int dataTypeComparator(const Node* a, const Node* b); // Comparator basé sur gain
void eventPrinter(const Node* e);                     // Affiche un Node (Event)

#endif
