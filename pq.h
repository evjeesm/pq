#include "deap.h"
#include <stdbool.h>

#define DEAP_D 4
#define DEAP_CREATE(P)   DEAP_FN(create,      DEAP_D, PQ_NODE(P))
#define DEAP_PUSH(P)     DEAP_FN(push,        DEAP_D, PQ_NODE(P))
#define DEAP_POP(P)      DEAP_FN(pop,         DEAP_D, PQ_NODE(P))
#define DEAP_GET_SIZE(P) DEAP_FN(get_size,    DEAP_D, PQ_NODE(P))
#define DEAP_GET_CAP(P)  DEAP_FN(get_capacity,DEAP_D, PQ_NODE(P))

#define DEAP_CAST(P, pq_ptr) ((DEAP(DEAP_D, PQ_NODE(P))*)(pq_ptr))

#define PQ_TEMPLATE(name,P) pq_ ## P ## name
#define PQ(P) PQ_TEMPLATE(_t,P)
#define PQ_FN(name,P) PQ_TEMPLATE(name,P)
#define PQ_NODE(P) pq_node_ ## P


#define PQ_DECLARE(P)                                                          \
  typedef struct PQ(P) PQ(P);                                                  \
  typedef struct PQ_NODE(P) PQ_NODE(P);                                        \
  struct PQ_NODE(P) {                                                          \
      P priority;                                                              \
      void *data;                                                              \
  };                                                                           \
                                                                               \
                                                                               \
  PQ(P)*     PQ_FN(create  ,P) (arena_t *const arena, const size_t capacity);  \
  void       PQ_FN(push    ,P) (PQ(P) *const pq, PQ_NODE(P) node);             \
  PQ_NODE(P) PQ_FN(pop     ,P) (PQ(P) *const pq);                              \
  bool       PQ_FN(is_empty,P) (PQ(P) *const pq);                              \
  bool       PQ_FN(is_full ,P) (PQ(P) *const pq);                              \


#define PQ_IMPLEMENT(P, is_prior)                                              \
  DEAP_IMPLEMENT(DEAP_D,PQ_NODE(P),is_prior)                                   \
                                                                               \
  struct PQ(P) {                                                               \
    DEAP(DEAP_D,PQ_NODE(P)) deap;                                              \
  };                                                                           \
                                                                               \
  PQ(P) * PQ_FN(create,P) (arena_t *const arena, const size_t capacity) {      \
      return (PQ(P)*) DEAP_CREATE(P)(capacity, arena);                         \
  }                                                                            \
                                                                               \
  void PQ_FN(push,P) (PQ(P) *const pq, PQ_NODE(P) node) {                      \
      DEAP_PUSH(P)(DEAP_CAST(P,pq), node);                                     \
  }                                                                            \
                                                                               \
  PQ_NODE(P) PQ_FN(pop,P) (PQ(P) *const pq) {                                  \
      return DEAP_POP(P)(DEAP_CAST(P,pq));                                     \
  }                                                                            \
                                                                               \
  bool PQ_FN(is_empty,P) (PQ(P) *const pq) {                                   \
      return ! DEAP_GET_SIZE(P)(DEAP_CAST(P,pq));                              \
  }                                                                            \
                                                                               \
  bool PQ_FN(is_full,P) (PQ(P) *const pq) {                                    \
      return DEAP_GET_SIZE(P)(DEAP_CAST(P,pq))                                 \
          == DEAP_GET_CAP(P)(DEAP_CAST(P,pq));                                 \
  }

