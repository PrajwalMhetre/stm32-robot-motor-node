#include "ring_buffer.h"
#include <assert.h>
#include <stdint.h>

int main(void)
{
    uint8_t storage[4];
    uint8_t output[4];
    ring_buffer_t ring;

    ring_buffer_init(&ring, storage, sizeof(storage));
    assert(ring_buffer_write(&ring, (const uint8_t *)"abc", 3U) == 3U);
    assert(ring_buffer_used(&ring) == 3U);
    assert(ring_buffer_read(&ring, output, 2U) == 2U);
    assert(output[0] == 'a');
    assert(output[1] == 'b');
    assert(ring_buffer_write(&ring, (const uint8_t *)"de", 2U) == 2U);
    assert(ring_buffer_read(&ring, output, 4U) == 3U);
    assert(output[0] == 'c');
    assert(output[1] == 'd');
    assert(output[2] == 'e');

    assert(ring_buffer_write(&ring, (const uint8_t *)"12345", 5U) == 4U);
    assert(ring_buffer_used(&ring) == 4U);

    return 0;
}
