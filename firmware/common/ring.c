#include "ring.h"

void rx_ring_init(rx_ring_t *ring)
{
    ring->head = 0U;
    ring->tail = 0U;
}

int rx_ring_push(rx_ring_t *ring, unsigned char byte)
{
    unsigned int head = ring->head;
    unsigned int next = (head + 1U) % RX_RING_SIZE;
    if (next == ring->tail)
        return 0;
    ring->data[head] = byte;
    ring->head = next;
    return 1;
}

int rx_ring_pop(rx_ring_t *ring, unsigned char *byte)
{
    unsigned int tail = ring->tail;
    if (tail == ring->head)
        return 0;
    *byte = ring->data[tail];
    ring->tail = (tail + 1U) % RX_RING_SIZE;
    return 1;
}
