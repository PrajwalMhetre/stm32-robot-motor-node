#include "ring_buffer.h"

void ring_buffer_init(ring_buffer_t *ring, uint8_t *storage, size_t capacity)
{
    if ((ring == NULL) || (storage == NULL) || (capacity == 0U)) {
        return;
    }
    ring->buffer = storage;
    ring->capacity = capacity;
    ring->read_index = 0U;
    ring->write_index = 0U;
    atomic_init(&ring->used, 0U);
}

size_t ring_buffer_write(ring_buffer_t *ring, const uint8_t *data, size_t length)
{
    size_t written = 0U;
    if ((ring == NULL) || (data == NULL) || (ring->buffer == NULL)) {
        return 0U;
    }

    while ((written < length) && (atomic_load(&ring->used) < ring->capacity)) {
        ring->buffer[ring->write_index] = data[written];
        ring->write_index = (ring->write_index + 1U) % ring->capacity;
        (void)atomic_fetch_add(&ring->used, 1U);
        ++written;
    }

    return written;
}

size_t ring_buffer_read(ring_buffer_t *ring, uint8_t *data, size_t length)
{
    size_t read = 0U;
    if ((ring == NULL) || (data == NULL) || (ring->buffer == NULL)) {
        return 0U;
    }

    while ((read < length) && (atomic_load(&ring->used) > 0U)) {
        data[read] = ring->buffer[ring->read_index];
        ring->read_index = (ring->read_index + 1U) % ring->capacity;
        (void)atomic_fetch_sub(&ring->used, 1U);
        ++read;
    }

    return read;
}

size_t ring_buffer_used(const ring_buffer_t *ring)
{
    return (ring == NULL) ? 0U : atomic_load(&ring->used);
}
