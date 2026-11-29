#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>

typedef struct {
    uint8_t *buffer;
    size_t capacity;
    volatile size_t read_index;
    volatile size_t write_index;
    atomic_size_t used;
} ring_buffer_t;

void ring_buffer_init(ring_buffer_t *ring, uint8_t *storage, size_t capacity);
size_t ring_buffer_write(ring_buffer_t *ring, const uint8_t *data, size_t length);
size_t ring_buffer_read(ring_buffer_t *ring, uint8_t *data, size_t length);
size_t ring_buffer_used(const ring_buffer_t *ring);

#endif
