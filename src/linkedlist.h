#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct LinkedList LinkedList;
typedef struct LinkedListIterator LinkedListIterator;

typedef enum LinkedListStatus LinkedListStatus;
typedef enum LinkedListIteratorStatus LinkedListIteratorStatus;

enum LinkedListStatus
{
    LINKEDLIST_OK = 0,
    LINKEDLIST_OUT_OF_MEMORY,
    LINKEDLIST_NULL_ARGUMENT,
    LINKEDLIST_INDEX_OUT_OF_BOUNDS,
    LINKEDLIST_INVALID_ELEMENT_SIZE
};

enum LinkedListIteratorStatus
{
    LINKEDLIST_ITERATOR_OK = 0,
    LINKEDLIST_ITERATOR_NULL_ARGUMENT,
    LINKEDLIST_ITERATOR_INVALID,
    LINKEDLIST_ITERATOR_END,
};

typedef bool (*LinkedListCompareFunction)(const void *left, const void *right);
typedef void (*LinkedListFreeFunction)(const void *value);

LinkedListStatus linkedlist_new(LinkedList **list, size_t element_size, LinkedListCompareFunction compare);
void linkedlist_free(LinkedList *list, LinkedListFreeFunction free_function);

LinkedListStatus linkedlist_clear(LinkedList *list, LinkedListFreeFunction free_function);
LinkedListStatus linkedlist_getcount(LinkedList *list, size_t *count);

LinkedListStatus linkedlist_exists(LinkedList *list, void *value, bool *exists);

LinkedListStatus linkedlist_get(LinkedList *list, size_t index, void *value);
LinkedListStatus linkedlist_set(LinkedList *list, size_t index, void *value, LinkedListFreeFunction free_function);

LinkedListStatus linkedlist_insert(LinkedList *list, size_t index, void *value);
LinkedListStatus linkedlist_append(LinkedList *list, void *value);
LinkedListStatus linkedlist_prepend(LinkedList *list, void *value);

LinkedListStatus linkedlist_remove(LinkedList *list, void *value, LinkedListFreeFunction free_function);
LinkedListStatus linkedlist_removeat(LinkedList *list, size_t index, LinkedListFreeFunction free_function);

LinkedListStatus linkedlist_iterator_new(LinkedList *list, LinkedListIterator **iterator);
void linkedlist_iterator_free(LinkedListIterator *iterator);

LinkedListIteratorStatus linkedlist_iterator_next(LinkedListIterator *iterator, void *value);
LinkedListIteratorStatus linkedlist_iterator_getvalue(LinkedListIterator *iterator, void *value);

#endif
