#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <iostream>
#include <string>

/*
   Nouveau DataType : Event
   - On teste ici la généricité du PriorityQueue
   - Chaque événement contient :
       idEvent : identifiant unique
       title   : titre de l'événement
       gain    : valeur servant de priorité dans le heap
   - La méthode scan() permet de remplir un DataType via l'entrée utilisateur
*/
struct DataType {
    int idEvent;
    std::string title;
    double gain;

    void scan() {
        std::cout << "Id Event: ";
        std::cin >> idEvent;
        std::cout << "Title: ";
        std::cin >> title;
        std::cout << "Gain: ";
        std::cin >> gain;
    }
};

// Alias pour Node, pour rester cohérent avec le heap
typedef DataType Node;

/* Comparator générique
   - Fonction pour comparer 2 DataType
   - Retourne :
       <0 si le premier a moins de priorité
       0  si égaux
       >0 si le premier a plus de priorité
   - Permet de rendre le heap générique pour tout type de DataType
*/
typedef int (*Comparator)(const DataType&, const DataType&);

/* Printer générique
   - Fonction pour afficher un DataType
   - Sépare la logique du heap de l’affichage
*/
typedef void (*Printer)(const DataType& data);

/*
   PriorityQueue (Max-Heap)
   - heapArray : tableau dynamique de pointeurs vers les Nodes
   - capacity : capacité maximale
   - size     : nombre actuel d’éléments dans le heap
   - comparator : fonction de comparaison pour le tri
   - printer : fonction d’affichage
*/
struct PriorityQueue {
    Node** heapArray;   // tableau dynamique de pointeurs vers les Nodes
    int capacity;       // capacité maximale du heap
    int size;           // nombre d'éléments actuellement dans le heap
    Comparator comparator; // fonction pour comparer deux Nodes
    Printer printer;       // fonction pour afficher un Node
};

/* Fonctions principales du heap */

// Crée un Node dynamique (copie du DataType passé)
Node* createNode(const DataType& data);

// Crée un PriorityQueue vide avec capacité et comparator
PriorityQueue* createQueue(int capacity, Comparator comparator);

// Crée un PriorityQueue à partir d’un tableau existant
PriorityQueue* createQueue(DataType* array, int size, Comparator comparator);

// Crée un PriorityQueue avec capacité, comparator et fonction d’affichage
PriorityQueue* createQueue(int capacity, Comparator comparator, Printer printer);

// Insère un DataType dans le heap, renvoie true si succès
bool insert(PriorityQueue& queue, DataType data);

// Supprime et retourne le max (racine du heap)
DataType deleteMax(PriorityQueue& queue);

// Retourne le max sans le supprimer
DataType peek(const PriorityQueue& queue);

// Vérifie si le heap est vide
bool isEmpty(const PriorityQueue& queue);

// Change la priorité d’un Node et rééquilibre le heap
void changePriority(PriorityQueue& queue, int index, const DataType& newData);

// Affiche le contenu du heap
void displayHeap(const PriorityQueue& queue);

// Comparator basé sur le gain (max heap)
int dataTypeComparator(const DataType& d1, const DataType& d2);

// Affiche un DataType
void eventPrinter(const DataType& e);

#endif
