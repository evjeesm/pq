#include "pq.h"

#include <stddef.h>
#include <stdio.h>

PQ_DECLARE(size_t)

typedef PQ_NODE(size_t) pq_node_t;
int is_prior(pq_node_t a, pq_node_t b);

PQ_IMPLEMENT(size_t, is_prior)

int is_prior(pq_node_t a, pq_node_t b)
{
    return b.priority - a.priority;
}

#define ARENA_IMPLEMENTATION
#include "arena.h"

typedef PQ(size_t) pq_t;
#define pq_create   PQ_FN(create, size_t)
#define pq_push     PQ_FN(push, size_t)
#define pq_pop      PQ_FN(pop, size_t)
#define pq_is_empty PQ_FN(is_empty, size_t)
#define pq_is_full  PQ_FN(is_full, size_t)

int main(void)
{
    arena_t *arena = heap_arena();

    pq_t *pq = pq_create(arena, 10);
    pq_push(pq, (pq_node_t){.priority=0, .data="hello "});
    pq_push(pq, (pq_node_t){.priority=5, .data="broski!"});
    pq_push(pq, (pq_node_t){.priority=1, .data="world, "});

    pq_node_t node;
    node = pq_pop(pq); printf("priority: %zu, %s\n", node.priority, (char*)node.data);
    node = pq_pop(pq); printf("priority: %zu, %s\n", node.priority, (char*)node.data);
    node = pq_pop(pq); printf("priority: %zu, %s\n", node.priority, (char*)node.data);

    free_heap_arena(arena);
    return 0;
}
