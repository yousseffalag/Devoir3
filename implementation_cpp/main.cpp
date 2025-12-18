#include "priorityqueue.h"

int main() {

    // Ancienne version NON générique (accédait à key)
    // PriorityQueue* theQueue = createQueue(20, dataTypeComparator);
    // insert(*theQueue, {70,1});
    // insert(*theQueue, {40,2});
    // insert(*theQueue, {100,3});
    // insert(*theQueue, {20,4});
    // displayHeap(*theQueue);
    // std::cout << "Max removed: "
    //           << deleteMax(*theQueue).key << std::endl;
    // changePriority(*theQueue, 1, 120);
    // displayHeap(*theQueue);

    // ✅ Version générique avec Event
    PriorityQueue* eventQueue = createQueue(10, dataTypeComparator, eventPrinter);

    // Insertion d'événements
    insert(*eventQueue, {1, "Concert", 5000.0});
    insert(*eventQueue, {2, "Conference", 2500.0});
    insert(*eventQueue, {3, "Hackathon", 8000.0});
    insert(*eventQueue, {4, "Meetup", 1200.0});

    std::cout << "Heap apres insertions:";
    displayHeap(*eventQueue);

    // Suppression du max
    DataType maxEvent = deleteMax(*eventQueue);
    std::cout << "\nEvent with max gain removed:\n";
    std::cout << "Id: " << maxEvent.idEvent
              << ", Title: " << maxEvent.title
              << ", Gain: " << maxEvent.gain << "\n";

    std::cout << "\nHeap apres suppression:";
    displayHeap(*eventQueue);

    // Modification du gain pour test de changePriority générique
    DataType updatedEvent = *eventQueue->heapArray[1];
    updatedEvent.gain = 10000.0; // deviens prioritaire
    changePriority(*eventQueue, 1, updatedEvent);

    std::cout << "\nHeap apres changement de priorite:";
    displayHeap(*eventQueue);

    return 0;
}
