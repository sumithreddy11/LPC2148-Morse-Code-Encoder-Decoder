#ifndef MORSE_H
#define MORSE_H

#define MORSE_MAX_SYMBOLS 5U

const char *morse_encode(char ch); /* NULL when unsupported; slash represents space */
char morse_decode(const char *token);

typedef struct {
    char token[MORSE_MAX_SYMBOLS + 1U];
    unsigned int length;
    int invalid;
} morse_parser_t;

void morse_parser_init(morse_parser_t *parser);
int morse_parser_feed(morse_parser_t *parser, char byte, char *decoded);

#endif
