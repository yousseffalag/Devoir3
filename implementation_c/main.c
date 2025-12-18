#include "priorityqueue.h"

int main() {
    // Création du heap avec capacité 10, comparator et printer
    PriorityQueue* eventQueue = createQueue(10, dataTypeComparator, eventPrinter);

    // Insertion des événements
    insert(eventQueue, (Node){1, "Concert", 5000.0});
    insert(eventQueue, (Node){2, "Conference", 2500.0});
    insert(eventQueue, (Node){3, "Hackathon", 8000.0});
    insert(eventQueue, (Node){4, "Meetup", 1200.0});

    printf("Heap apres insertions:\n");
    displayHeap(eventQueue);

    // Suppression du max
    Node maxEvent = deleteMax(eventQueue);
    printf("\nEvent with max gain removed:\n");
    eventPrinter(&maxEvent);
    printf("\n");

    printf("\nHeap apres suppression:\n");
    displayHeap(eventQueue);

    // Modification du gain d'un événement pour tester changePriority
    Node updatedEvent = *eventQueue->heapArray[1];
    updatedEvent.gain = 10000.0; // devient prioritaire
    changePriority(eventQueue, 1, &updatedEvent);

    printf("\nHeap apres changement de priorite:\n");
    displayHeap(eventQueue);

    return 0;
}
