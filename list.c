#include "list.h"

list_t* list_alloc() {
    list_t *l = (list_t*)malloc(sizeof(list_t));
    l->head = NULL;
    return l;
}

void list_free(list_t *l) {
    node_t *curr = l->head;
    while (curr != NULL) {
        node_t *tmp = curr;
        curr = curr->next;
        free(tmp);
    }
    free(l);
}

void list_add_to_front(list_t *l, int value) {
    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = l->head;
    l->head = new_node;
}

void list_add_to_back(list_t *l, int value) {
    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = NULL;

    if (l->head == NULL) {
        l->head = new_node;
        return;
    }

    node_t *curr = l->head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = new_node;
}

void list_add_at_index(list_t *l, int index, int value) {
    if (index <= 0 || l->head == NULL) {
        list_add_to_front(l, value);
        return;
    }

    node_t *curr = l->head;
    int i = 0;
    while (curr->next != NULL && i < index - 1) {
        curr = curr->next;
        i++;
    }

    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = curr->next;
    curr->next = new_node;
}


int list_remove_from_front(list_t *l) {
    if (l->head == NULL) return -1;
    node_t *tmp = l->head;
    int val = tmp->value;
    l->head = tmp->next;
    free(tmp);
    return val;
}

int list_remove_from_back(list_t *l) {
    if (l->head == NULL) return -1;
    if (l->head->next == NULL) {
        int val = l->head->value;
        free(l->head);
        l->head = NULL;
        return val;
    }

    node_t *curr = l->head;
    while (curr->next->next != NULL) {
        curr = curr->next;
    }

    int val = curr->next->value;
    free(curr->next);
    curr->next = NULL;
    return val;
}

int list_remove_at_index(list_t *l, int index) {
    if (index <= 0) return list_remove_from_front(l);

    node_t *curr = l->head;
    for (int i = 0; curr != NULL && i < index - 1; i++) {
        curr = curr->next;
    }

    if (curr == NULL || curr->next == NULL) return -1;

    node_t *tmp = curr->next;
    int val = tmp->value;
    curr->next = tmp->next;
    free(tmp);
    return val;
}

int list_is_in(list_t *l, int value) {
    node_t *curr = l->head;
    while (curr != NULL) {
        if (curr->value == value) return 1;
        curr = curr->next;
    }
    return 0;
}

int list_get_elem_at(list_t *l, int index) {
    node_t *curr = l->head;
    for (int i = 0; curr != NULL && i < index; i++) {
        curr = curr->next;
    }
    if (curr == NULL) return -1;
    return curr->value;
}

int list_length(list_t *l) {
    int count = 0;
    node_t *curr = l->head;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

char* listToString(list_t *l) {
    static char buffer[1024];
    buffer[0] = '\0';
    node_t *curr = l->head;
    while (curr != NULL) {
        char temp[32];
        sprintf(temp, "%d->", curr->value);
        strcat(buffer, temp);
        curr = curr->next;
    }
    strcat(buffer, "NULL");
    return buffer;
}
