#include <stddef.h>
#include <string.h>
#include "morse.h"

static const char * const alpha[26] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--.."
};
static const char * const digits[10] = {
    "-----", ".----", "..---", "...--", "....-", ".....",
    "-....", "--...", "---..", "----."
};

const char *morse_encode(char ch)
{
    if (ch >= 'a' && ch <= 'z')
        ch = (char)(ch - 'a' + 'A');
    if (ch >= 'A' && ch <= 'Z')
        return alpha[ch - 'A'];
    if (ch >= '0' && ch <= '9')
        return digits[ch - '0'];
    return ch == ' ' ? "/" : NULL;
}

char morse_decode(const char *token)
{
    unsigned int i;
    if (strcmp(token, "/") == 0)
        return ' ';
    for (i = 0U; i < 26U; ++i)
        if (strcmp(token, alpha[i]) == 0)
            return (char)('A' + i);
    for (i = 0U; i < 10U; ++i)
        if (strcmp(token, digits[i]) == 0)
            return (char)('0' + i);
    return '?';
}

void morse_parser_init(morse_parser_t *parser)
{
    parser->length = 0U;
    parser->invalid = 0;
}

int morse_parser_feed(morse_parser_t *parser, char byte, char *decoded)
{
    if (byte == '\n' || byte == '\r' || byte == ' ')
    {
        if (parser->length == 0U && !parser->invalid)
            return 0;
        parser->token[parser->length] = '\0';
        *decoded = parser->invalid ? '?' : morse_decode(parser->token);
        morse_parser_init(parser);
        return 1;
    }
    if (byte != '.' && byte != '-' && byte != '/')
        parser->invalid = 1;
    if (parser->length >= MORSE_MAX_SYMBOLS)
        parser->invalid = 1;
    else if (!parser->invalid)
        parser->token[parser->length++] = byte;
    return 0;
}
