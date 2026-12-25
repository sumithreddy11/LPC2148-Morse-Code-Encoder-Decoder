#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../firmware/common/morse.h"
#include "../firmware/common/ring.h"

static void round_trip(void)
{
    char c;
    for (c = 'A'; c <= 'Z'; ++c)
    {
        assert(morse_decode(morse_encode(c)) == c);
        assert(morse_decode(morse_encode((char)(c - 'A' + 'a'))) == c);
    }
    for (c = '0'; c <= '9'; ++c)
        assert(morse_decode(morse_encode(c)) == c);
    assert(strcmp(morse_encode('S'), "...") == 0);
    assert(strcmp(morse_encode('O'), "---") == 0);
    assert(morse_decode(morse_encode(' ')) == ' ');
    assert(morse_encode('@') == NULL);
    assert(morse_decode("......") == '?');
}

static void protocol(void)
{
    morse_parser_t p;
    char result[32], ch;
    const char *wire = "...\n---\n...\r\n/\n.----\n";
    unsigned int n = 0U;
    morse_parser_init(&p);
    while (*wire)
        if (morse_parser_feed(&p, *wire++, &ch))
            result[n++] = ch;
    result[n] = '\0';
    assert(strcmp(result, "SOS 1") == 0);
    wire = "......\nx\n\n.-\n";
    n = 0U;
    while (*wire)
        if (morse_parser_feed(&p, *wire++, &ch))
            result[n++] = ch;
    result[n] = '\0';
    assert(strcmp(result, "??A") == 0);
    p.invalid = 1;
    assert(morse_parser_feed(&p, '\n', &ch) && ch == '?');
}

static void ring(void)
{
    rx_ring_t r;
    unsigned int i;
    unsigned char c;
    rx_ring_init(&r);
    assert(!rx_ring_pop(&r, &c));
    for (i = 0; i < RX_RING_SIZE - 1U; ++i)
        assert(rx_ring_push(&r, (unsigned char)i));
    assert(!rx_ring_push(&r, 0));
    for (i = 0; i < 100U; ++i)
        assert(rx_ring_pop(&r, &c) && c == i);
    for (i = 0; i < 100U; ++i)
        assert(rx_ring_push(&r, (unsigned char)(i + 127U)));
    for (i = 100U; i < 227U; ++i)
        assert(rx_ring_pop(&r, &c) && c == i);
    assert(!rx_ring_pop(&r, &c));
}

int main(void)
{
    round_trip();
    protocol();
    ring();
    puts("PASS: Morse round-trip, framing, invalid tokens and ring wrap/full/empty");
    return 0;
}
