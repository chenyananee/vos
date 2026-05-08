/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include "vos_list.h"

void vos_list_init(vos_list_t *list)
{
    list->head = VOS_NULL;
    list->tail = VOS_NULL;
    list->count = 0;
}

void vos_list_insert_head(vos_list_t *list, vos_list_node_t *node)
{
    node->prev = VOS_NULL;
    node->next = list->head;

    if (list->head != VOS_NULL)
    {
        list->head->prev = node;
    }

    list->head = node;

    if (list->tail == VOS_NULL)
    {
        list->tail = node;
    }

    list->count++;
}

void vos_list_insert_tail(vos_list_t *list, vos_list_node_t *node)
{
    node->next = VOS_NULL;
    node->prev = list->tail;

    if (list->tail != VOS_NULL)
    {
        list->tail->next = node;
    }

    list->tail = node;

    if (list->head == VOS_NULL)
    {
        list->head = node;
    }

    list->count++;
}

void vos_list_remove(vos_list_t *list, vos_list_node_t *node)
{
    if (list == VOS_NULL || node == VOS_NULL)
    {
        return;
    }

    if (node->prev != VOS_NULL)
    {
        node->prev->next = node->next;
    }
    else
    {
        list->head = node->next;
    }

    if (node->next != VOS_NULL)
    {
        node->next->prev = node->prev;
    }
    else
    {
        list->tail = node->prev;
    }

    node->prev = VOS_NULL;
    node->next = VOS_NULL;

    list->count--;
}

vos_list_node_t* vos_list_head(vos_list_t *list)
{
    return list->head;
}

vos_list_node_t* vos_list_tail(vos_list_t *list)
{
    return list->tail;
}

vos_list_node_t* vos_list_next(vos_list_node_t *node)
{
    return node->next;
}

vos_size_t vos_list_count(vos_list_t *list)
{
    return list->count;
}
