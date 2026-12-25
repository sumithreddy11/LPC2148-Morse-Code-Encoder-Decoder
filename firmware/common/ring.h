#ifndef RX_RING_H
#define RX_RING_H

#define RX_RING_SIZE 128U
/* One slot is reserved to distinguish full from empty.
 * UART ISR is the sole producer; foreground is the sole consumer. */
typedef struct {
    volatile unsigned int head;
    volatile unsigned int tail;
    volatile unsigned char data[RX_RING_SIZE];
} rx_ring_t;

void rx_ring_init(rx_ring_t *ring);
int rx_ring_push(rx_ring_t *ring, unsigned char byte);
int rx_ring_pop(rx_ring_t *ring, unsigned char *byte);

#endif
