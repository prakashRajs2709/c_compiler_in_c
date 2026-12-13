#ifndef DS_H
#define DS_H
#endif
#include<stdarg.h>
#include<stdio.h>
#include<stdint.h>

#ifndef DSHDEF
#ifdef DSH_STATIC
#define DSHDEF static
#else
#define DSHDEF extern
#endif
#endif

typedef struct ds_allocator{
    uint8_t *start;
    uint8_t *prev;
    uint8_t *top;
    uint64_t size;
} ds_allocator;

DSHDEF void ds_allocator_init(ds_allocator *allocator,uint8_t *start,uint64_t size);
DSHDEF void ds_allocator_dump(ds_allocator *allocator);
DSHDEF void *ds_allocator_alloc(ds_allocator *allocator,uint64_t size);
DSHDEF void ds_allocator_free(ds_allocator *allocator,void *ptr);

typedef struct ds_dynamic_array{
    struct ds_allocator *allocator;
    void *items;
    unsigned int item_size;
    unsigned int count;
    unsigned int capacity;
} ds_dynamic_array;

DSHDEF void ds_dynamic_array_init_allocator(ds_dynamic_array *da,unsigned int item_size,struct ds_allocator *allocator);
DSHDEF void ds_dynamic_array_init(ds_dynamic_array *da,unsigned int item_size);
DSHDEF int ds_dynamic_array_append(ds_dynamic_array *da,const void *item);
DSHDEF int ds_dynamic_array_pop(ds_dynamic_array *da, const void **item);
DSHDEF int ds_dynamic_array_append_many(ds_dynamic_array *da,void **new_items,unsigned int new_items_count);
DSHDEF int ds_dynamic_array_get(ds_dynamic_array *da,unsigned int index,void *item);
DSHDEF void ds_dynamic_array_get_ref(ds_dynamic_array *da,unsigned int index,void **item);
DSHDEF int ds_dynamic_array_copy(ds_dynamic_array *da,ds_dynamic_array *copy);
DSHDEF void ds_dynamic_array_sort(ds_dynamic_array *da,int(*compare)(const void *,const void *));
DSHDEF int ds_dynamic_array_reverse(ds_dynamic_array *da);
DSHDEF int ds_dynamic_array_swap(ds_dynamic_array *da,unsigned int index1,unsigned int index2);
DSHDEF void ds_dynamic_array_free(ds_dynamic_array *da);

typedef struct priority_queue{
    ds_dynamic_array *items;
    int(*compare)(const void *,const void *);
}ds_priority_queue;

DSHDEF void ds_priority_queue_init_allocator(

);