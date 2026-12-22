#ifndef _PQ_SIZE_T_
#define _PQ_SIZE_T_

#include "pq.h"

#include <stddef.h>

PQ_DECLARE(size_t)
typedef PQ(size_t) pq_t;
typedef PQ_NODE(size_t) pq_node_t;

#define pq_create   PQ_FN(create, size_t)
#define pq_push     PQ_FN(push, size_t)
#define pq_pop      PQ_FN(pop, size_t)
#define pq_is_empty PQ_FN(is_empty, size_t)
#define pq_is_full  PQ_FN(is_full, size_t)

int is_prior(pq_node_t a, pq_node_t b);

#endif /*_PQ_SIZE_T_*/
