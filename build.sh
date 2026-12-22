#!/bin/sh

STD=c17

gcc -Wall -Wextra -Wno-override-init -std=$STD -o pq_demo_lib.o -c pq_demo_lib.c
gcc -Wall -Wextra -Wno-override-init -std=$STD -o pq_size.o -c  pq_size_t.c
gcc -Wall -Wextra pq_demo_lib.o pq_size.o
