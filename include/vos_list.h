/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_LIST_H
#define VOS_LIST_H

#include "vos_types.h"

typedef struct vos_list_node
{
    struct vos_list_node *next;
    struct vos_list_node *prev;
} vos_list_node_t;

typedef struct
{
    vos_list_node_t *head;
    vos_list_node_t *tail;
    vos_size_t count;
} vos_list_t;

/**
 * @brief Initialize list
 *
 * @param[out]  list    List instance
 */
void vos_list_init(vos_list_t *list);

/**
 * @brief Insert node at head
 *
 * @param[out]  list    List instance
 * @param[in]   node    Node to insert
 */
void vos_list_insert_head(vos_list_t *list, vos_list_node_t *node);

/**
 * @brief Insert node at tail
 *
 * @param[out]  list    List instance
 * @param[in]   node    Node to insert
 */
void vos_list_insert_tail(vos_list_t *list, vos_list_node_t *node);

/**
 * @brief Remove node from list
 *
 * @param[out]  list    List instance
 * @param[in]   node    Node to remove
 */
void vos_list_remove(vos_list_t *list, vos_list_node_t *node);

/**
 * @brief Get first node
 *
 * @param[in]   list    List instance
 *
 * @return Pointer to first node, VOS_NULL if empty
 */
vos_list_node_t* vos_list_head(vos_list_t *list);

/**
 * @brief Get last node
 *
 * @param[in]   list    List instance
 *
 * @return Pointer to last node, VOS_NULL if empty
 */
vos_list_node_t* vos_list_tail(vos_list_t *list);

/**
 * @brief Get next node
 *
 * @param[in]   node    Current node
 *
 * @return Pointer to next node, VOS_NULL if end
 */
vos_list_node_t* vos_list_next(vos_list_node_t *node);

/**
 * @brief Get node count
 *
 * @param[in]   list    List instance
 *
 * @return Number of nodes in list
 */
vos_size_t vos_list_count(vos_list_t *list);

#define vos_list_entry(node, type, member) \
    ((type *)((vos_u8_t *)(node) - (vos_size_t)(&((type *)0)->member)))

#define vos_list_foreach(list, node) \
    for (node = (list)->head; node != VOS_NULL; node = node->next)

#endif /* VOS_LIST_H */
