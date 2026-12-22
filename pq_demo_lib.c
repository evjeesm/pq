
#include "pq_size_t.h"

#include <stdio.h>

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

int is_prior(pq_node_t a, pq_node_t b)
{
    return b.priority - a.priority;
}
