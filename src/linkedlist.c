#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdalign.h>

#include "linkedlist.h"

typedef struct LinkedListNode LinkedListNode;

struct LinkedList
{
    LinkedListNode *start;
    LinkedListNode *end;
    size_t count;
    size_t element_size;
    LinkedListCompareFunction compare;
    LinkedListFreeFunction free;
    size_t version;
};

struct LinkedListNode
{
    LinkedListNode *previous;
    LinkedListNode *next;
    alignas(max_align_t) unsigned char value[];
};

struct LinkedListIterator
{
    LinkedList *list;
    LinkedListNode *current;
    LinkedListNode *next;
    size_t version;
};

static LinkedListNode *get_node_by_value(LinkedList *list, void *value);
static LinkedListNode *get_node_at_index(LinkedList *list, size_t index);
static LinkedListNode *new_node(LinkedList *list, void *value);
static void detach_node(LinkedList *list, LinkedListNode *node);

LinkedListStatus linkedlist_new(LinkedList **list, size_t element_size, LinkedListCompareFunction compare_function, LinkedListFreeFunction free_function)
{
    if (list == NULL || compare_function == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (element_size == 0 || element_size > SIZE_MAX - sizeof(LinkedListNode))
    {
        return LINKEDLIST_INVALID_ELEMENT_SIZE;
    }

    LinkedList *new = malloc(sizeof(LinkedList));

    if (new == NULL)
    {
        *list = NULL;
        return LINKEDLIST_OUT_OF_MEMORY;
    }

    new->start = NULL;
    new->end = NULL;
    new->count = 0;
    new->element_size = element_size;
    new->compare = compare_function;
    new->free = free_function;
    new->version = 0;

    *list = new;

    return LINKEDLIST_OK;
}

void linkedlist_free(LinkedList *list)
{
    if (list == NULL)
    {
        return;
    }

    linkedlist_clear(list);

    free(list);
}

LinkedListStatus linkedlist_clear(LinkedList *list)
{
    if (list == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (list->count == 0)
    {
        return LINKEDLIST_OK;
    }

    LinkedListNode *node = list->start;
    while (node != NULL)
    {
        if (list->free != NULL)
        {
            list->free(node->value);
        }

        LinkedListNode *next = node->next;

        free(node);

        node = next;
    }

    list->start = NULL;
    list->end = NULL;
    list->count = 0;

    list->version++;

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_getcount(LinkedList *list, size_t *count)
{
    if (list == NULL || count == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    *count = list->count;

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_exists(LinkedList *list, void *value, bool *exists)
{
    if (list == NULL || value == NULL || exists == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    *exists = get_node_by_value(list, value) != NULL;

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_indexof(LinkedList *list, void *value, size_t *index)
{
    if (list == NULL || value == NULL || index == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    *index = -1;

    LinkedListNode *node = list->start;
    for (size_t i = 0; i < list->count; i++)
    {
        if (list->compare(node->value, value))
        {
            *index = i;
            break;
        }
    }

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_get(LinkedList *list, size_t index, void *value)
{
    if (list == NULL || value == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (index >= list->count)
    {
        return LINKEDLIST_INDEX_OUT_OF_BOUNDS;
    }

    LinkedListNode *node = get_node_at_index(list, index);

    memcpy(value, node->value, list->element_size);

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_set(LinkedList *list, size_t index, void *value)
{
    if (list == NULL || value == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (index >= list->count)
    {
        return LINKEDLIST_INDEX_OUT_OF_BOUNDS;
    }

    LinkedListNode *node = get_node_at_index(list, index);

    if (list->free != NULL)
    {
        list->free(node->value);
    }

    memcpy(node->value, value, list->element_size);

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_insert(LinkedList *list, size_t index, void *value)
{
    if (list == NULL || value == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (index > list->count)
    {
        return LINKEDLIST_INDEX_OUT_OF_BOUNDS;
    }

    LinkedListNode *new = new_node(list, value);
    if (new == NULL)
    {
        return LINKEDLIST_OUT_OF_MEMORY;
    }

    if (list->count == 0)
    {
        list->start = new;
        list->end = new;
        list->count = 1;

        list->version++;

        return LINKEDLIST_OK;
    }

    if (index == 0 || index == list->count)
    {
        if (index == 0)
        {
            new->next = list->start;
            new->next->previous = new;
            list->start = new;
        }

        if (index == list->count)
        {
            new->previous = list->end;
            new->previous->next = new;
            list->end = new;
        }
    }
    else
    {
        LinkedListNode *node = get_node_at_index(list, index);

        new->previous = node->previous;
        new->next = node;

        node->previous->next = new;
        node->previous = new;
    }

    list->count++;

    list->version++;

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_append(LinkedList *list, void *value)
{
    if (list == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    return linkedlist_insert(list, list->count, value);
}

LinkedListStatus linkedlist_prepend(LinkedList *list, void *value)
{
    return linkedlist_insert(list, 0, value);
}

LinkedListStatus linkedlist_remove(LinkedList *list, void *value)
{
    if (list == NULL || value == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    LinkedListNode *node = get_node_by_value(list, value);

    if (node == NULL)
    {
        return LINKEDLIST_OK;
    }

    detach_node(list, node);

    if (list->free != NULL)
    {
        list->free(node->value);
    }

    free(node);

    list->count--;

    list->version++;

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_remove_at(LinkedList *list, size_t index)
{
    if (list == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (index >= list->count)
    {
        return LINKEDLIST_INDEX_OUT_OF_BOUNDS;
    }

    LinkedListNode *node = get_node_at_index(list, index);

    detach_node(list, node);

    if (list->free != NULL)
    {
        list->free(node->value);
    }

    free(node);

    list->count--;

    list->version++;

    return LINKEDLIST_OK;
}

LinkedListStatus linkedlist_remove_first(LinkedList *list)
{
    if (list == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (list->count == 0)
    {
        return LINKEDLIST_OK;
    }

    return linkedlist_remove_at(list, 0);
}

LinkedListStatus linkedlist_remove_last(LinkedList *list)
{
    if (list == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    if (list->count == 0)
    {
        return LINKEDLIST_OK;
    }

    return linkedlist_remove_at(list, list->count - 1);
}

LinkedListStatus linkedlist_iterator_new(LinkedList *list, LinkedListIterator **iterator)
{
    if (list == NULL || iterator == NULL)
    {
        return LINKEDLIST_NULL_ARGUMENT;
    }

    *iterator = NULL;

    LinkedListIterator *new = malloc(sizeof(LinkedListIterator));

    if (new == NULL)
    {
        return LINKEDLIST_OUT_OF_MEMORY;
    }

    new->list = list;
    new->current = NULL;
    new->next = list->start;
    new->version = list->version;

    *iterator = new;

    return LINKEDLIST_OK;
}

void linkedlist_iterator_free(LinkedListIterator *iterator)
{
    if (iterator == NULL)
    {
        return;
    }

    free(iterator);
}

LinkedListIteratorStatus linkedlist_iterator_next(LinkedListIterator *iterator, void *value)
{
    if (iterator == NULL || value == NULL)
    {
        return LINKEDLIST_ITERATOR_NULL_ARGUMENT;
    }

    if (iterator->list->version != iterator->version)
    {
        return LINKEDLIST_ITERATOR_INVALID;
    }

    if (iterator->next == NULL)
    {
        return LINKEDLIST_ITERATOR_END;
    }

    iterator->current = iterator->next;
    iterator->next = iterator->current->next;

    memcpy(value, iterator->current->value, iterator->list->element_size);

    return LINKEDLIST_ITERATOR_OK;
}

LinkedListIteratorStatus linkedlist_iterator_getvalue(LinkedListIterator *iterator, void *value)
{
    if (iterator == NULL || value == NULL)
    {
        return LINKEDLIST_ITERATOR_NULL_ARGUMENT;
    }

    if (iterator->current == NULL || iterator->list->version != iterator->version)
    {
        return LINKEDLIST_ITERATOR_INVALID;
    }

    memcpy(value, iterator->current->value, iterator->list->element_size);

    return LINKEDLIST_ITERATOR_OK;
}

LinkedListNode *get_node_by_value(LinkedList *list, void *value)
{
    if (list->count == 0)
    {
        return NULL;
    }

    LinkedListNode *node = list->start;
    while (node != NULL)
    {
        bool equals = list->compare(node->value, value);

        if (equals)
        {
            return node;
        }

        node = node->next;
    }

    return NULL;
}

LinkedListNode *get_node_at_index(LinkedList *list, size_t index)
{
    if (index >= list->count)
    {
        return NULL;
    }

    LinkedListNode *node;
    if (index <= list->count / 2)
    {
        node = list->start;
        for (size_t i = 0; i < index; i++)
        {
            node = node->next;
        }

        return node;
    }

    index = list->count - index - 1;

    node = list->end;
    for (size_t i = 0; i < index; i++)
    {
        node = node->previous;
    }

    return node;
}

LinkedListNode *new_node(LinkedList *list, void *value)
{
    LinkedListNode *node = malloc(sizeof(LinkedListNode) + list->element_size);

    if (node == NULL)
    {
        return NULL;
    }

    node->previous = NULL;
    node->next = NULL;
    memcpy(node->value, value, list->element_size);

    return node;
}

void detach_node(LinkedList *list, LinkedListNode *node)
{
    if (node->previous != NULL)
    {
        node->previous->next = node->next;
    }
    else
    {
        list->start = node->next;
    }

    if (node->next != NULL)
    {
        node->next->previous = node->previous;
    }
    else
    {
        list->end = node->previous;
    }

    node->previous = NULL;
    node->next = NULL;
}
